//
// Copyright (c) 2026 Dmitry Arkhipov (grisumbras@yandex.ru)
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//
// Official repository: https://github.com/boostorg/json
//

#ifndef BOOST_JSON_BENCH_MESH_HPP
#define BOOST_JSON_BENCH_MESH_HPP

#include <boost/describe/class.hpp>
#include <boost/optional.hpp>
#include <vector>

namespace boost {
namespace json {
namespace mesh {

struct batch
{
    std::vector<std::size_t> indexRange;
    std::vector<std::size_t> usedBones;
    std::vector<std::size_t> vertexRange;
};
BOOST_DESCRIBE_STRUCT( batch, (), (indexRange, usedBones, vertexRange) )

struct morph_targets
{
    optional<int> missing;
};
BOOST_DESCRIBE_STRUCT( morph_targets, (), (missing) )

using influence = std::pair<double, double>;

struct data
{
   std::vector<batch> batches;
   std::vector<std::size_t> colors;
   std::vector<std::size_t> indices;
   std::vector<influence> influences;
   std::vector<double> normals;
   std::vector<double> positions;
   std::vector<double> tex0;
   morph_targets morphTargets;
};
BOOST_DESCRIBE_STRUCT(
    data,
    (),
    ( batches,
      colors,
      indices,
      influences,
      normals,
      positions,
      tex0,
      morphTargets )
)

} // namespace mesh

struct mesh_support
{
    using type = mesh::data;
    static constexpr char const* const name = "mesh.json";
};

struct mesh_pretty_support
{
    using type = mesh::data;
    static constexpr char const* const name = "mesh.pretty.json";
};

} // namespace json
} // namespace boost

#endif // BOOST_JSON_BENCH_MESH_HPP
