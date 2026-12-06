#include "common/log.hh"

#include <common/bspfile.hh>
#include <common/cmdlib.hh>
#include <common/numeric_cast.hh>

// kdm_dheader_t
void kdm_dheader_t::stream_write(std::ostream &s) const
{
	s <= std::tie(ident, version, lumps);
}

void kdm_dheader_t::stream_read(std::istream &s)
{
	s >= std::tie(ident, version, lumps);
}

// kdm_dmodel_t
kdm_dmodel_t::kdm_dmodel_t(const dmodelh2_t &model)
	: mins(model.mins),
	maxs(model.maxs),
	origin(model.origin),
	headnode(model.headnode[0]),
	firstface(model.firstface),
	numfaces(model.numfaces)
{
}

kdm_dmodel_t::operator dmodelh2_t() const
{
	return { mins, maxs, origin, {headnode},
		0, // visleafs
		firstface, numfaces };
}

void kdm_dmodel_t::stream_write(std::ostream &s) const
{
	s <= std::tie(mins, maxs, origin, headnode, firstface, numfaces);
}

void kdm_dmodel_t::stream_read(std::istream &s)
{
	s >= std::tie(mins, maxs, origin, headnode, firstface, numfaces);
}

// kdm_dnode_t
kdm_dnode_t::kdm_dnode_t(const bsp2_dnode_t &model)
	: planenum(model.planenum),
	children(model.children),
	mins(aabb_mins_cast<int16_t>(model.mins, "dnode_t::mins")),
	maxs(aabb_maxs_cast<int16_t>(model.maxs, "dnode_t::maxs")),
	firstface(numeric_cast<uint16_t>(model.firstface, "dnode_t::firstface")),
	numfaces(numeric_cast<uint16_t>(model.numfaces, "dnode_t::numfaces"))
{
}

kdm_dnode_t::operator bsp2_dnode_t() const
{
	return { planenum, children, aabb_mins_cast<float>(mins, "dnode_t::mins"),
		aabb_mins_cast<float>(maxs, "dnode_t::maxs"), firstface, numfaces };
}

void kdm_dnode_t::stream_write(std::ostream &s) const
{
	s <= std::tie(planenum, children, mins, maxs, firstface, numfaces);
}

void kdm_dnode_t::stream_read(std::istream &s)
{
	s >= std::tie(planenum, children, mins, maxs, firstface, numfaces);
}

// kdm_texinfo_t
kdm_texinfo_t::kdm_texinfo_t(const mtexinfo_t &model)
	: vecs(model.vecs),
	flags(model.flags.native_kdm),
	value(model.value),
	nexttexinfo(model.nexttexinfo)
{
	if (!string_copy_to_array_z(model.texturename, texture)) {
		logging::print("WARNING: texture name '{}' was truncated to fit in kdm_texinfo_t ({} bytes)\n",
			model.texturename, texture.size());
	}
}

// convert to mbsp_t
kdm_texinfo_t::operator mtexinfo_t() const
{
	bool texturename_ok;
	std::string texturename = string_copy_from_array_z(texture, &texturename_ok);

	if (!texturename_ok) {
		logging::print("WARNING: texture name {} was not zero-terminated", texturename);
	}

	return { vecs, {.native_kdm = static_cast<kdm_surf_flags_t>(flags)}, -1, value, texturename, nexttexinfo };
}

void kdm_texinfo_t::stream_write(std::ostream &s) const
{
	s <= std::tie(vecs, flags, value, texture, nexttexinfo);
}

void kdm_texinfo_t::stream_read(std::istream &s)
{
	s >= std::tie(vecs, flags, value, texture, nexttexinfo);
}

// kdm_dface_t
kdm_dface_t::kdm_dface_t(const mface_t &model)
	: planenum(numeric_cast<uint16_t>(model.planenum, "dface_t::planenum")),
	side(numeric_cast<int16_t>(model.side, "dface_t::side")),
	firstedge(model.firstedge),
	numedges(numeric_cast<int16_t>(model.numedges, "dface_t::numedges")),
	texinfo(numeric_cast<int16_t>(model.texinfo, "dface_t::texinfo")),
	styles(styles_mface_to_dface<decltype(styles)>(model.styles)),
	lightofs(model.lightofs)
{
}

kdm_dface_t::operator mface_t() const
{
	return { planenum, side, firstedge, numedges, texinfo, styles_dface_to_mface(styles), lightofs };
}

void kdm_dface_t::stream_write(std::ostream &s) const
{
	s <= std::tie(planenum, side, firstedge, numedges, texinfo, styles, lightofs);
}

void kdm_dface_t::stream_read(std::istream &s)
{
	s >= std::tie(planenum, side, firstedge, numedges, texinfo, styles, lightofs);
}


// q2_dleaf_t
kdm_dleaf_t::kdm_dleaf_t(const mleaf_t &model)
	: contents(model.contents),
	cluster(numeric_cast<int16_t>(model.cluster, "dleaf_t::cluster")),
	area(numeric_cast<int16_t>(model.area, "dleaf_t::area")),
	mins(aabb_mins_cast<int16_t>(model.mins, "dleaf_t::mins")),
	maxs(aabb_mins_cast<int16_t>(model.maxs, "dleaf_t::maxs")),
	firstleafface(numeric_cast<uint16_t>(model.firstmarksurface, "dleaf_t::firstmarksurface")),
	numleaffaces(numeric_cast<uint16_t>(model.nummarksurfaces, "dleaf_t::nummarksurfaces")),
	firstleafbrush(numeric_cast<uint16_t>(model.firstleafbrush, "dleaf_t::firstleafbrush")),
	numleafbrushes(numeric_cast<uint16_t>(model.numleafbrushes, "dleaf_t::numleafbrushes"))
{
}

kdm_dleaf_t::operator mleaf_t() const
{
	return { contents, -1, aabb_mins_cast<float>(mins, "dleaf_t::mins"), aabb_mins_cast<float>(maxs, "dleaf_t::maxs"),
		firstleafface, numleaffaces, {}, cluster, area, firstleafbrush, numleafbrushes };
}

void kdm_dleaf_t::stream_write(std::ostream &s) const
{
	s <= std::tie(contents, cluster, area, mins, maxs, firstleafface, numleaffaces, firstleafbrush, numleafbrushes);
}

void kdm_dleaf_t::stream_read(std::istream &s)
{
	s >= std::tie(contents, cluster, area, mins, maxs, firstleafface, numleaffaces, firstleafbrush, numleafbrushes);
}

// q2_dbrushside_t
kdm_dbrushside_t::kdm_dbrushside_t(const mbrushside_t &model)
	: planenum(numeric_cast<uint16_t>(model.planenum, "dbrushside_t::planenum")),
	texinfo(numeric_cast<int16_t>(model.texinfo, "dbrushside_t::texinfo"))
{
}

kdm_dbrushside_t::operator mbrushside_t() const
{
	return { planenum, texinfo };
}

void kdm_dbrushside_t::stream_write(std::ostream &s) const
{
	s <= std::tie(planenum, texinfo);
}

void kdm_dbrushside_t::stream_read(std::istream &s)
{
	s >= std::tie(planenum, texinfo);
}