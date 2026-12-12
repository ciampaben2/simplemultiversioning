#include <cstdint>
#include <vector>

namespace math {
    #define CONCAT_IMPL(A, B) A##B
    #define CONCAT(A, B) CONCAT_IMPL(A, B)

    #ifndef SMV_NAME
        #define SMV_NAME
    #endif
    
    #define SMV_FUNC_NAME_math_add CONCAT(SMV_NAME, _add)
    #define SMV_FUNC_NAME_math_sub CONCAT(SMV_NAME, _sub)
    #define SMV_FUNC_NAME_math_mul CONCAT(SMV_NAME, _mul)
    #define SMV_FUNC_NAME_math_div CONCAT(SMV_NAME, _div)

    void SMV_FUNC_NAME_math_add(std::vector<float>& a, const std::vector<float>& b) {
        for (std::size_t i = 0; i < a.size(); i++) {
            a[i] += b.at(i);
        }
    }

    void SMV_FUNC_NAME_math_sub(std::vector<float>& a, const std::vector<float>& b) {
        for (std::size_t i = 0; i < a.size(); i++) {
            a[i] -= b.at(i);
        }
    }

    void SMV_FUNC_NAME_math_mul(std::vector<float>& a, const std::vector<float>& b) {
        for (std::size_t i = 0; i < a.size(); i++) {
            a[i] *= b.at(i);
        }
    }

    void SMV_FUNC_NAME_math_div(std::vector<float>& a, const std::vector<float>& b) {
        for (std::size_t i = 0; i < a.size(); i++) {
            a[i] /= b.at(i);
        }
    }
}