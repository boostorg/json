#include <conv/implementations.hpp>
#include <conv/direct_impl.hpp>

namespace boost {
namespace json {
namespace bench {

#if defined(BOOST_DESCRIBE_CXX14)
template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<mesh_support> ) const;
template clock_type::duration boost_direct_impl::parser::operator()( supported_file_index<mesh_pretty_support> ) const;
template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<mesh_support> ) const;
template clock_type::duration boost_direct_impl::serializer::operator()( supported_file_index<mesh_pretty_support> ) const;
#endif // defined(BOOST_DESCRIBE_CXX14)

} // namespace bench
} // namespace json
} //  namespace boost
