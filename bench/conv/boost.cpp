#include <conv/implementations.hpp>

#include <boost/json/monotonic_resource.hpp>
#include <boost/json/parse.hpp>
#include <boost/json/parser.hpp>
#include <boost/json/serializer.hpp>

namespace boost {
namespace json {
namespace bench {

clock_type::duration
boost_impl::parse(file_item const& fi, std::size_t repeat) const
{
    auto const start = clock_type::now();
    parser p( {}, get_parse_options() );
    while(repeat--)
    {
        monotonic_resource mr;
        storage_ptr sp;
        if( is_pool_ )
            sp = &mr;
        p.reset( std::move(sp) );

        p.write( fi.text.data(), fi.text.size() );
        mpl::mp_with_index<supported_file_count>(
            fi.index, convert_from_value{p.release()});
    }
    return clock_type::now() - start;
}

clock_type::duration
boost_impl::serialize(file_item const& fi, std::size_t repeat) const
{
    monotonic_resource mr;
    storage_ptr sp;
    if(is_pool_)
        sp = &mr;
    value jv = boost::json::parse( fi.text, std::move(sp) );
    data_holder data = construct_data(fi.index, jv);

    auto const start = clock_type::now();
    serializer sr;
    string out;
    out.reserve(512);
    while(repeat--)
    {
        mpl::mp_with_index<supported_file_count>(
            fi.index, convert_to_value{data, jv});
        sr.reset(&jv);
        out.clear();
        for(;;)
        {
            out.grow(sr.read(
                out.end(),
                out.capacity() -
                    out.size()).size());
            if(sr.done())
                break;
            out.reserve(
                out.capacity() + 1);
        }
    }
    return clock_type::now() - start;
}

} // namespace bench
} // namespace json
} //  namespace boost
