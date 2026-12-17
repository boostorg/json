#include <conv/implementations.hpp>

#include <boost/json/parse_into.hpp>
#include <boost/json/serializer.hpp>

namespace boost {
namespace json {
namespace bench {

#if defined(BOOST_DESCRIBE_CXX14)

template< class I >
clock_type::duration
boost_direct_impl::parser::operator()(I) const
{
    auto const start = clock_type::now();
    while(repeat--)
    {
        using data_type = typename supported_file_at<I>::type;
        data_type v;
        boost::system::error_code ec;
        parser_for<data_type> p(opts, &v);

        auto const n = p.write_some(
            false, fi.text.data(), fi.text.size(), ec );
        if( !ec.failed() && n < fi.text.size() )
            ec = error::extra_data;
        if( ec.failed() )
            throw boost::system::system_error(ec);
    }
    return clock_type::now() - start;
}

template< class I >
clock_type::duration
boost_direct_impl::serializer::operator()(I) const
{
    typename supported_file_at<I>::type v;
    boost::json::parse_into(v, fi.text);

    auto const start = clock_type::now();
    boost::json::serializer sr;
    string out;
    out.reserve(512);
    while(repeat--)
    {
        sr.reset(&v);
        out.clear();
        for(;;)
        {
            auto const sv = sr.read(
                out.end(), out.capacity() - out.size() );
            out.grow( sv.size() );
            if( sr.done() )
                break;
            out.reserve( out.capacity() + 1 );
        }
    }
    return clock_type::now() - start;
}

#endif // defined(BOOST_DESCRIBE_CXX14)

} // namespace bench
} // namespace json
} //  namespace boost
