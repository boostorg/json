//
// Copyright (c) 2026 Dmitry Arkhipov (grisumbras@yandex.ru)
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//
// Official repository: https://github.com/boostorg/json
//

#ifndef BOOST_JSON_BENCH_RANDOM_HPP
#define BOOST_JSON_BENCH_RANDOM_HPP

#include <boost/describe/class.hpp>
#include <string>
#include <vector>

namespace boost {
namespace json {
namespace random {

struct person_brief
{
    std::string name;
    std::string phone;
    std::size_t id;
};
BOOST_DESCRIBE_STRUCT ( person_brief, (), (name, phone, id) )

struct person : person_brief
{
    std::vector<person_brief> friends;
    std::string avatar;
    std::string company;
    std::string email;
    std::string birthDate;
    std::string field;
    std::size_t age;
    bool admin;
};
BOOST_DESCRIBE_STRUCT
(
    person,
    (person_brief),
    (friends, avatar, company, email, birthDate, field, age, admin)
)

struct query
{
    std::vector<person> result;
    std::string jsonrpc;
    std::size_t id;
    std::size_t total;
};
BOOST_DESCRIBE_STRUCT( query, (), (result, jsonrpc, id, total) )

} // namespace instruments

struct random_support
{
    using type = random::query;
    static constexpr char const* const name = "random.json";
};

} // namespace json
} // namespace boost

#endif // BOOST_JSON_BENCH_RANDOM_HPP
