#include <conv/implementations.hpp>

#include <boost/json/monotonic_resource.hpp>
#include <boost/json/parse.hpp>
#include <boost/json/serialize.hpp>

namespace boost {
namespace json {
namespace bench {

clock_type::duration
boost_simple_impl::parse(file_item const& fi, std::size_t repeat) const
{
    auto const start = clock_type::now();
    while(repeat--)
    {
        monotonic_resource mr;
        storage_ptr sp;
        if( is_pool_ )
            sp = &mr;

        auto jv = boost::json::parse(
            fi.text, std::move(sp), get_parse_options() );
        mpl::mp_with_index<supported_file_count>(
            fi.index, convert_from_value{jv});
    }
    return clock_type::now() - start;
}

clock_type::duration
boost_simple_impl::serialize(file_item const& fi, std::size_t repeat) const
{
    monotonic_resource mr;
    storage_ptr sp;
    if(is_pool_)
        sp = &mr;
    auto jv = boost::json::parse( fi.text, std::move(sp) );
    auto data = construct_data(fi.index, jv);

    auto const start = clock_type::now();
    std::string out;
    while(repeat--)
    {
        mpl::mp_with_index<supported_file_count>(
            fi.index, convert_to_value{data, jv});
        out = boost::json::serialize(jv);
    }
    return clock_type::now() - start;
}

} // namespace bench
} // namespace json
} //  namespace boost
