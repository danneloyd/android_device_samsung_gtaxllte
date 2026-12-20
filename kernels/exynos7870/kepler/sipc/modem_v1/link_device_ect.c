/*
 * Copyright (C) 2010 Samsung Electronics.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/io.h>
#include <linux/of_reserved_mem.h>
#include <linux/slab.h>
#include <linux/unaligned.h>
#include "link_device_ect.h"

/* S-BOOT PARA/DVFS layout, Samsung ect_parser.c. Offsets are relative
 * to the beginning of each directory. Never follow firmware pointers. */
struct cursor {
	const u8 *ptr;
	size_t left;
};

static bool take32(struct cursor *c, u32 *out)
{
	if (c->left < 4)
		return false;
	*out = get_unaligned_le32(c->ptr);
	c->ptr += 4;
	c->left -= 4;
	return true;
}

static const char *name_field(struct cursor *c)
{
	const char *p;
	u32 n;

	if (!take32(c, &n) || n > 255 || ALIGN(n + 1, 4) > c->left)
		return NULL;
	p = (const char *)c->ptr;
	if (strnlen(p, n + 1) != n)
		return NULL;
	c->ptr += ALIGN(n + 1, 4);
	c->left -= ALIGN(n + 1, 4);
	return p;
}

static bool lookup(struct cursor root, unsigned int header,
		   const char *key, struct cursor *out)
{
	struct cursor c = root;
	u32 count, off, start = 0, end = root.left, i;
	const char *name;

	if (header > c.left)
		return false;
	c.ptr += header;
	c.left -= header;
	if (!take32(&c, &count) || !count || count > 128)
		return false;
	for (i = 0; i < count; ++i) {
		name = name_field(&c);
		if (!name || !take32(&c, &off) || off >= root.left || (off & 3))
			return false;
		if (!strcmp(name, key)) {
			if (start)
				return false;
			start = off;
		}
	}
	if (!start || start < root.left - c.left)
		return false;
	c.ptr = root.ptr + header + 4;
	c.left = root.left - header - 4;
	for (i = 0; i < count; ++i) {
		if (!name_field(&c) || !take32(&c, &off))
			return false;
		if (off > start && off < end)
			end = off;
	}
	out->ptr = root.ptr + start;
	out->left = end - start;
	return true;
}

static int parse_tables(const u8 *buf, size_t cap, struct ect_table_data *out)
{
	static const char *const names[] = {
		"dvfs_cpucl0", "dvfs_cpucl1", "dvfs_mif", "dvfs_int"
	};
	static const char tags[][4] = { "CL0", "CL1", "MIF", "INT" };
	struct cursor root, dvfs, c;
	u32 version, clocks, levels, freq, ignored, i, j;

	if (cap < 16 || memcmp(buf, "PARA", 4))
		return -EINVAL;
	root.ptr = buf;
	root.left = get_unaligned_le32(buf + 8);
	if (root.left > cap || !lookup(root, 12, "DVFS", &dvfs) || dvfs.left < 12)
		return -EINVAL;
	version = get_unaligned_le32(dvfs.ptr);
	if (version != 1 && version != 2)
		return -EINVAL;
	for (i = 0; i < MAX_TABLE_COUNT; ++i) {
		struct freq_table *t = &out->ect_table[i];

		if (!lookup(dvfs, 8, names[i], &c))
			return -EINVAL;
		for (j = 0; j < (version == 2 ? 4 : 2); j++)
			if (!take32(&c, &ignored))
				return -EINVAL;
		if (!take32(&c, &clocks) || clocks > 1024 ||
		    !take32(&c, &levels) || !levels || levels > FREQ_MAX_LV)
			return -EINVAL;
		for (j = 0; j < clocks; j++)
			if (!name_field(&c))
				return -EINVAL;
		for (j = levels; j; j--) {
			if (!take32(&c, &freq) || !take32(&c, &ignored) ||
			    !freq || freq > 4000000 ||
			    (j < levels && freq >= t->freq[j]))
				return -EINVAL;
			t->freq[j - 1] = freq;
		}
		t->num_of_table = levels;
		memcpy(t->tag, tags[i], 4);
	}
	memcpy(out->parser_version, "CT0", 4);
	return 0;
}

int exynos_devfreq_parse_ect(struct ect_table_data *table)
{
	struct device_node *np;
	struct reserved_mem *r;
	void __iomem *io;
	u8 *buf;
	int ret;

	np = of_find_node_by_path("/reserved-memory/ect@90000000");
	if (!np)
		return -ENODEV;
	r = of_reserved_mem_lookup(np);
	ret = of_property_read_bool(np, "no-map");
	of_node_put(np);
	if (!ret || !r || r->base != 0x90000000 || r->size != 0x14000)
		return -EINVAL;
	buf = kvmalloc(r->size, GFP_KERNEL);
	if (!buf)
		return -ENOMEM;
	io = ioremap_wc(r->base, r->size);
	if (!io) {
		kvfree(buf);
		return -ENOMEM;
	}
	memcpy_fromio(buf, io, r->size);
	iounmap(io);
	ret = parse_tables(buf, r->size, table);
	kvfree(buf);
	if (ret)
		memset(table, 0, sizeof(*table));
	return ret;
}
