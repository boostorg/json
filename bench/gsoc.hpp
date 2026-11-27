//
// Copyright (c) 2026 Dmitry Arkhipov (grisumbras@yandex.ru)
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//
// Official repository: https://github.com/boostorg/json
//

#ifndef BOOST_JSON_BENCH_GSOC_HPP
#define BOOST_JSON_BENCH_GSOC_HPP

#include <boost/describe/class.hpp>
#include <boost/optional/optional.hpp>
#include <map>
#include <string>

namespace boost {
namespace json {
namespace gsoc {

struct organisation
{
    // "@type": "Organization",
    std::string name;
    std::string disambiguatingDescription;
    std::string description;
    std::string url;
    std::string logo;
};
BOOST_DESCRIBE_STRUCT
(
    organisation,
    (),
    (name, disambiguatingDescription, description, url, logo)
)

struct person
{
    // "@type": "Person",
    std::string name;
};
BOOST_DESCRIBE_STRUCT( person, (), (name) )

struct submission
{
    // "@context": "http://schema.org",
    // "@type": "SoftwareSourceCode",
    std::string name;
    std::string description;
    organisation sponsor;
    person author;
};
BOOST_DESCRIBE_STRUCT( submission, (), (name, description, sponsor, author) )

} // namespace gsoc

struct gsoc_support
{
    using type = std::map<std::string, gsoc::submission>;
    static constexpr char const* const name = "gsoc-2018.json";
};

} // namespace json
} // namespace boost

#endif // BOOST_JSON_BENCH_GSOC_HPP
