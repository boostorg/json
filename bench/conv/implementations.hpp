//
// Copyright (c) 2026 Dmitry Arkhipov (grisumbras@yandex.ru)
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//
// Official repository: https://github.com/boostorg/json
//

#ifndef BOOST_JSON_BENCH_CONV_IMPLEMENTATIONS_HPP
#define BOOST_JSON_BENCH_CONV_IMPLEMENTATIONS_HPP

#include <boost/json/parse_options.hpp>
#include <boost/json/string_view.hpp>
#include <boost/json/value.hpp>
#include <boost/json/value_to.hpp>
#include <boost/json/value_from.hpp>

#include <boost/mp11/algorithm.hpp>

#include <chrono>
#include <memory>
#include <string>
#include <vector>

#include "apache_builds.hpp"
#include "canada.hpp"
#include "citm_catalog.hpp"
#include "gsoc.hpp"
#include "instruments.hpp"
#include "mesh.hpp"
#include "random.hpp"

namespace boost {
namespace json {
namespace bench {

namespace mpl = boost::mp11;

extern std::string s_tests;
extern std::string s_impls;
extern std::size_t s_trials;
extern std::string s_branch;
extern std::string s_alloc;
extern std::string s_num_mode;

using clock_type = std::chrono::steady_clock;

struct file_item
{
    string_view name;
    std::string text;
    int index;
};

using file_list = std::vector<file_item>;

class any_impl
{
    std::string name_;
    parse_options popts_;

    virtual
    clock_type::duration
    parse(file_item const& fi, std::size_t repeat) const = 0;

    virtual
    clock_type::duration
    serialize(file_item const& fi, std::size_t repeat) const = 0;

protected:
    clock_type::duration
    skip() const
    {
        return clock_type::duration::zero();
    }

    parse_options const&
    get_parse_options() const noexcept
    {
        return popts_;
    }

public:
    using operation = auto (any_impl::*)
        (file_item const& fi, std::size_t repeat) const
        -> clock_type::duration;

    any_impl(
        string_view base_name,
        string_view flavor,
        bool is_boost,
        bool is_pool,
        parse_options const& popts)
        : popts_(popts)
    {
        std::string extra;
        switch( popts_.numbers )
        {
        case number_precision::precise:
            extra = "precise numbers";
            break;
        case number_precision::none:
            extra = "no numbers";
            break;
        default:
            break;
        }

        if( is_pool )
        {
            if( !extra.empty() )
                extra = '+' + extra;
            extra = "pool" + extra;
        }

        if( !flavor.empty() )
        {
            if( !extra.empty() )
                extra = '+' + extra;
            extra.insert( extra.begin(), flavor.begin(), flavor.end() );
        }

        if( !extra.empty() )
            extra = " (" + extra + ')';

        if( is_boost && !s_branch.empty() )
            extra += ' ' + s_branch;

        name_ = base_name;
        name_ += extra;
    }

    virtual ~any_impl() = default;

    clock_type::duration
    bench(string_view verb, file_item const& fi, std::size_t repeat) const
    {
        if( fi.index < 0 )
            return skip();

        if(verb == "Parse")
            return parse(fi, repeat);

        BOOST_ASSERT(verb == "Serialize");
        return serialize(fi, repeat);
    }

    string_view
    name() const noexcept
    {
        return name_;
    }
};

using impl_ptr = std::unique_ptr<any_impl const>;
using impl_list = std::vector<impl_ptr>;

#if defined(BOOST_DESCRIBE_CXX14)
struct numbers_support
{
    using type = std::vector<double>;
    static constexpr char const* const name = "numbers.json";
};

using supported_files = mpl::mp_list<
    apache_builds_support,
    canada_support,
    citm_catalog_support,
    gsoc_support,
    instruments_support,
    mesh_support,
    mesh_pretty_support,
    numbers_support,
    random_support>;
#else
struct mock_type_support
{
    using type = int;
    static constexpr char const* const name = "";
};
using supported_files = mpl::mp_list<mock_type_support>;
#endif // defined(BOOST_DESCRIBE_CXX14)

using supported_file_count = mpl::mp_size<supported_files>;

template< class I >
using supported_file_at = mpl::mp_at<supported_files, I>;

template< class C >
using supported_file_index = mpl::mp_find<supported_files, C>;


class base_boost_impl : public any_impl
{
protected:
    bool is_pool_;

    struct delete_data
    {
        std::size_t index;

        struct deleter
        {
            void* data;

            template< class I >
            void operator()(I) const
            {
                using data_type = typename supported_file_at<I>::type;
                delete reinterpret_cast<data_type*>(data);
            }
        };

        void operator()(void* data)
        {
            mpl::mp_with_index<supported_file_count>( index, deleter{data} );
        }
    };

    using data_holder = std::unique_ptr<void, delete_data>;

    struct convert_from_value
    {
        value const& jv;

        template< class I >
        void operator()(I) const
        {
            using data_type = typename supported_file_at<I>::type;
            auto data = value_to<data_type>(jv);
            (void)data;
        }
    };

    struct convert_to_value
    {
        data_holder& data;
        value& jv;

        template< class I >
        BOOST_NOINLINE
        void operator()(I) const
        {
            using data_type = typename supported_file_at<I>::type;
            value_from( *reinterpret_cast<data_type*>( data.get() ), jv );
        }
    };

    struct data_constructor
    {
        data_holder& data;
        value const& jv;

        template< class I >
        void operator()(I) const
        {
            using data_type = typename supported_file_at<I>::type;
            auto const ptr = new data_type{};
            data.reset(ptr);
            *ptr = value_to<data_type>(jv);
        }
    };

    static
    data_holder
    construct_data(std::size_t file_index, value const& jv)
    {
        data_holder result;
        mpl::mp_with_index<supported_file_count>(
            file_index, data_constructor{result, jv} );
        return result;
    }

public:
    base_boost_impl(
        string_view flavor, bool is_pool, parse_options const& popts)
        : any_impl("boost", flavor, true, is_pool, popts)
        , is_pool_(is_pool)
    {}
};

class boost_impl : public base_boost_impl
{
public:
    boost_impl(bool is_pool, parse_options const& popts)
        : base_boost_impl("", is_pool, popts)
    {}

    clock_type::duration
    parse(file_item const& fi, std::size_t repeat) const override;

    clock_type::duration
    serialize(file_item const& fi, std::size_t repeat) const override;
};

class boost_simple_impl : public base_boost_impl
{
public:
    boost_simple_impl(bool is_pool, parse_options const& popts)
        : base_boost_impl("convenient", is_pool, popts)
    {}

    clock_type::duration
    parse(file_item const& fi, std::size_t repeat) const override;

    clock_type::duration
    serialize(file_item const& fi, std::size_t repeat) const override;
};

class boost_operator_impl : public base_boost_impl
{
public:
    boost_operator_impl(bool is_pool, parse_options const& popts)
        : base_boost_impl("operators", is_pool, popts)
    {}

    clock_type::duration
    parse(file_item const& fi, std::size_t repeat) const override;

    clock_type::duration
    serialize(file_item const& fi, std::size_t repeat) const override;
};

class boost_direct_impl : public base_boost_impl
{
    struct parser
    {
        file_item const& fi;
        parse_options const& opts;
        std::size_t& repeat;

        template< class I >
        clock_type::duration operator()(I) const;
    };

    struct serializer
    {
        file_item const& fi;
        parse_options const& opts;
        std::size_t& repeat;

        template< class I >
        clock_type::duration operator()(I) const;
    };

public:
    boost_direct_impl(parse_options const& popts)
        : base_boost_impl("direct", false, popts)
    {}

    clock_type::duration
    parse(file_item const& fi, std::size_t repeat) const override;

    clock_type::duration
    serialize(file_item const& fi, std::size_t repeat) const override;
};

#if defined(BOOST_DESCRIBE_CXX14)
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<apache_builds_support> ) const;
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<canada_support> ) const;
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<citm_catalog_support> ) const;
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<gsoc_support> ) const;
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<instruments_support> ) const;
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<mesh_support> ) const;
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<mesh_pretty_support> ) const;
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<numbers_support> ) const;
extern template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<random_support> ) const;

extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<apache_builds_support> ) const;
extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<canada_support> ) const;
extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<citm_catalog_support> ) const;
extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<gsoc_support> ) const;
extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<instruments_support> ) const;
extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<mesh_support> ) const;
extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<mesh_pretty_support> ) const;
extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<numbers_support> ) const;
extern template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<random_support> ) const;
#else
template< class C >
clock_type::duration
boost_direct_impl::parser::operator()( C ) const
{
    return {};
}

template< class C >
clock_type::duration
boost_direct_impl::serializer::operator()( C ) const
{
    return {};
}
#endif // defined(BOOST_DESCRIBE_CXX14)

} // namespace bench
} // namespace json
} // namespace boost

#endif // BOOST_JSON_BENCH_CONV_IMPLEMENTATIONS_HPP
