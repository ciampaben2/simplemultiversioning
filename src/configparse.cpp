#include <string_view>

#include <boost/json/src.hpp>
#include <boost/describe.hpp>

#include "../include/enums.hpp"
#include "../include/classes.hpp"
#include "../include/configparse.hpp"

BOOST_DESCRIBE_STRUCT(VersionConfig, (), (version_name, obj_file_path, compile_cmd, support_flag, support_macro));
BOOST_DESCRIBE_STRUCT(FunctionSig, (), (namespaces, return_type, name, param_list, suffix));
BOOST_DESCRIBE_STRUCT(OverallConfig, (), (input_source_path, function_sigs, versions, output_header_path, output_source_path, includes));

ErrCode parseConfig(OverallConfig& output, const std::string& input) {
    boost::system::error_code ec;
    boost::json::value jv = boost::json::parse(input, ec);
    if (ec) return 1;
    
    boost::system::result<OverallConfig> res = boost::json::try_value_to<OverallConfig>(jv);
    if (!res) return 2;

    output = *res;
    
    return 0;
}