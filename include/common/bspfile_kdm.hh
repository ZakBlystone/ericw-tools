#pragma once

#include <cinttypes>
#include <array>
#include <iosfwd>
#include <vector>
#include <string>

#include <common/qvec.hh>
#include <common/bitflags.hh>
#include <common/bspfile_common.hh>
#include <common/bspfile_generic.hh>

constexpr int32_t KDM_BSPVERSION = 1;
constexpr int32_t KDM_BSPIDENT = (('P' << 24) + ('S' << 16) + ('B' << 8) + 'K');

enum kdm_lump_t
{
	KDM_LUMP_ENTITIES,
	KDM_LUMP_PLANES,
	KDM_LUMP_VERTEXES,
	KDM_LUMP_VISIBILITY,
	KDM_LUMP_NODES,
	KDM_LUMP_TEXINFO,
	KDM_LUMP_FACES,
	KDM_LUMP_LIGHTING,
	KDM_LUMP_LEAFS,
	KDM_LUMP_LEAFFACES,
	KDM_LUMP_LEAFBRUSHES,
	KDM_LUMP_EDGES,
	KDM_LUMP_SURFEDGES,
	KDM_LUMP_MODELS,
	KDM_LUMP_BRUSHES,
	KDM_LUMP_BRUSHSIDES,
	KDM_LUMP_AREAS,
	KDM_LUMP_AREAPORTALS,

	KDM_HEADER_LUMPS
};

struct kdm_dheader_t
{
	int32_t ident;
	int32_t version;
	std::array<lump_t, KDM_HEADER_LUMPS> lumps;

	// serialize for streams
	void stream_write(std::ostream &s) const;
	void stream_read(std::istream &s);
};

struct kdm_dmodel_t
{
	qvec3f mins;
	qvec3f maxs;
	qvec3f origin; // for sounds or lights
	int32_t headnode;
	int32_t firstface;
	int32_t numfaces; // submodels just draw faces
	// without walking the bsp tree

	kdm_dmodel_t() = default;

	// convert from mbsp_t
	explicit kdm_dmodel_t(const dmodelh2_t &model);

	// convert to mbsp_t
	explicit operator dmodelh2_t() const;

	// serialize for streams
	void stream_write(std::ostream &s) const;
	void stream_read(std::istream &s);
};

enum kdm_contents_t : int32_t
{
	KDM_CONTENTS_EMPTY = 0,
	KDM_CONTENTS_SOLID = nth_bit(0), // an eye is never valid in a solid
	KDM_CONTENTS_CHARACTER = nth_bit(1), // translucent, but not watery
	KDM_CONTENTS_UNUSED_0 = nth_bit(2),
	KDM_CONTENTS_LAVA = nth_bit(3),
	KDM_CONTENTS_SLIME = nth_bit(4),
	KDM_CONTENTS_WATER = nth_bit(5),
	KDM_CONTENTS_ILLUSORY = nth_bit(6),

	KDM_CONTENTS_TRIGGER = nth_bit(7),
	KDM_CONTENTS_UNUSED_1 = nth_bit(8),
	KDM_CONTENTS_UNUSED_2 = nth_bit(9),
	KDM_CONTENTS_UNUSED_3 = nth_bit(10),
	KDM_CONTENTS_UNUSED_4 = nth_bit(11),
	KDM_CONTENTS_UNUSED_5 = nth_bit(12),
	KDM_CONTENTS_UNUSED_6 = nth_bit(13),
	KDM_CONTENTS_UNUSED_7 = nth_bit(14),

	KDM_LAST_VISIBLE_CONTENTS = KDM_CONTENTS_ILLUSORY,
	KDM_ALL_VISIBLE_CONTENTS = KDM_CONTENTS_SOLID | KDM_CONTENTS_CHARACTER | KDM_CONTENTS_LAVA | KDM_CONTENTS_SLIME,

	KDM_CONTENTS_LIQUID = (KDM_CONTENTS_LAVA | KDM_CONTENTS_SLIME | KDM_CONTENTS_WATER),

	// remaining contents are non-visible, and don't eat brushes

	KDM_CONTENTS_AREAPORTAL = nth_bit(15),

	KDM_CONTENTS_PLAYERCLIP = nth_bit(16),
	KDM_CONTENTS_BOTCLIP = nth_bit(17),

	// currents can be added to any other contents, and may be mixed
	KDM_CONTENTS_UNUSED_8 = nth_bit(18),
	KDM_CONTENTS_UNUSED_9 = nth_bit(19),
	KDM_CONTENTS_UNUSED_10 = nth_bit(20),
	KDM_CONTENTS_UNUSED_11 = nth_bit(21),
	KDM_CONTENTS_UNUSED_12 = nth_bit(22),
	KDM_CONTENTS_UNUSED_13 = nth_bit(23),

	KDM_CONTENTS_ORIGIN = nth_bit(24), // removed before bsping an entity

	KDM_CONTENTS_UNUSED_14 = nth_bit(25), // should never be on a brush, only in game
	KDM_CONTENTS_UNUSED_15 = nth_bit(26),
	KDM_CONTENTS_DETAIL = nth_bit(27), // brushes to be added after vis leafs
	KDM_CONTENTS_TRANSLUCENT = nth_bit(28), // auto set if any surface has trans
	KDM_CONTENTS_UNUSED_16 = nth_bit(29),

	KDM_CONTENTS_OCCLUDER = nth_bit(30),
	KDM_CONTENTS_UNUSED_17 = nth_bit(31)
};

struct kdm_dnode_t
{
	int32_t planenum;
	twosided<int32_t> children; // negative numbers are -(leafs+1), not nodes
	qvec3s mins; // for frustom culling
	qvec3s maxs;
	uint16_t firstface;
	uint16_t numfaces; // counting both sides

	kdm_dnode_t() = default;

	// convert from mbsp_t
	explicit kdm_dnode_t(const bsp2_dnode_t &model);

	// convert to mbsp_t
	explicit operator bsp2_dnode_t() const;

	// serialize for streams
	void stream_write(std::ostream &s) const;
	void stream_read(std::istream &s);
};

enum kdm_surf_flags_t : int32_t
{
	KDM_SURF_LIGHT = nth_bit(0), // value will hold the light strength
	KDM_SURF_SKY = nth_bit(2), // don't draw, but add to skybox
	KDM_SURF_TRANSLUCENT = nth_bit(3),
	KDM_SURF_NODRAW = nth_bit(7), // don't bother referencing the texture
	KDM_SURF_HINT = nth_bit(8), // make a primary bsp splitter
	KDM_SURF_SKIP = nth_bit(9), // ONLY FOR HINT! "nodraw" = Q1 "skip"
};

static constexpr int32_t KDM_SURF_ALL = KDM_SURF_LIGHT | KDM_SURF_SKY | KDM_SURF_TRANSLUCENT | KDM_SURF_NODRAW | KDM_SURF_HINT |
KDM_SURF_SKIP;

struct kdm_texinfo_t
{
	texvecf vecs; // [s/t][xyz offset]
	int32_t flags; // miptex flags + overrides
	int32_t value; // light emission, etc
	std::array<char, 128> texture; // texture name (textures/*.wal)
	int32_t nexttexinfo; // for animations, -1 = end of chain

	kdm_texinfo_t() = default;

	// convert from mbsp_t
	explicit kdm_texinfo_t(const mtexinfo_t &model);

	// convert to mbsp_t
	explicit operator mtexinfo_t() const;

	// serialize for streams
	void stream_write(std::ostream &s) const;
	void stream_read(std::istream &s);
};

static constexpr size_t KDM_MAXLIGHTMAPS = 4;

struct kdm_dface_t
{
	uint16_t planenum; // NOTE: only difference from bsp29_dface_t
	int16_t side;
	int32_t firstedge; // we must support > 64k edges
	int16_t numedges;
	int16_t texinfo;

	// lighting info
	std::array<uint8_t, KDM_MAXLIGHTMAPS> styles;
	int32_t lightofs; // start of [numstyles*surfsize] samples

	kdm_dface_t() = default;

	// convert from mbsp_t
	explicit kdm_dface_t(const mface_t &model);

	// convert to mbsp_t
	explicit operator mface_t() const;

	// serialize for streams
	void stream_write(std::ostream &s) const;
	void stream_read(std::istream &s);
};

struct kdm_dleaf_t
{
	int32_t contents; // OR of all brushes (not needed?)

	int16_t cluster;
	int16_t area;

	qvec3s mins; // for frustum culling
	qvec3s maxs;

	uint16_t firstleafface;
	uint16_t numleaffaces;

	uint16_t firstleafbrush;
	uint16_t numleafbrushes;

	kdm_dleaf_t() = default;

	// convert from mbsp_t
	explicit kdm_dleaf_t(const mleaf_t &model);

	// convert to mbsp_t
	explicit operator mleaf_t() const;

	// serialize for streams
	void stream_write(std::ostream &s) const;
	void stream_read(std::istream &s);
};

struct kdm_dbrushside_t
{
	uint16_t planenum; // facing out of the leaf
	int16_t texinfo;

	kdm_dbrushside_t() = default;

	// convert from mbsp_t
	explicit kdm_dbrushside_t(const mbrushside_t &model);

	// convert to mbsp_t
	explicit operator mbrushside_t() const;

	// serialize for streams
	void stream_write(std::ostream &s) const;
	void stream_read(std::istream &s);
};

struct kdmbsp_t
{
	std::vector<kdm_dmodel_t> dmodels;

	mvis_t dvis;

	std::vector<uint8_t> dlightdata;
	std::string dentdata;
	std::vector<kdm_dleaf_t> dleafs;
	std::vector<dplane_t> dplanes;
	std::vector<qvec3f> dvertexes;
	std::vector<kdm_dnode_t> dnodes;
	std::vector<kdm_texinfo_t> texinfo;
	std::vector<kdm_dface_t> dfaces;
	std::vector<bsp2_dedge_t> dedges;
	std::vector<uint32_t> dleaffaces;
	std::vector<uint32_t> dleafbrushes;
	std::vector<int32_t> dsurfedges;
	std::vector<darea_t> dareas;
	std::vector<dareaportal_t> dareaportals;
	std::vector<dbrush_t> dbrushes;
	std::vector<kdm_dbrushside_t> dbrushsides;
};

extern const bspversion_t bspver_kdm;