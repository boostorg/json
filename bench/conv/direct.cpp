#include <conv/implementations.hpp>

namespace boost {
namespace json {
namespace bench {

clock_type::duration
boost_direct_impl::parse(file_item const& fi, std::size_t repeat) const
{
    return mpl::mp_with_index<supported_file_count>(
        fi.index, parser{fi, get_parse_options(), repeat} );
}

clock_type::duration
boost_direct_impl::serialize(file_item const& fi, std::size_t repeat) const
{
    return mpl::mp_with_index<supported_file_count>(
        fi.index, serializer{fi, get_parse_options(), repeat} );
}

} // namespace bench
} // namespace json
} //  namespace boost
