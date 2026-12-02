#include "script_filter.hpp"
#include "tokenizer.hpp"

#include <algorithm>
#include <memory>
#include <numeric>
#include <stdexcept>
#ifdef _WIN32
#include <type_traits>
#include <windows.h>
#include <icu.h>
#else
#include <dlfcn.h>
#include <unicode/uchar.h>
#include <unicode/uscript.h>
#include <unicode/utf8.h>
#endif

namespace pk {
namespace {

// The Windows and macOS system libraries export the plain C names. Other ICU
// builds use the symbol names selected by their headers (e.g. u_getIntPropertyValue_78).
#if defined(_WIN32) || defined(__APPLE__)
#define PK_ICU_SYMBOL(name) #name
#else
#define PK_ICU_STRINGIFY(name) #name
#define PK_ICU_SYMBOL(name) PK_ICU_STRINGIFY(name)
#endif

struct Icu {
#ifdef _WIN32
    static constexpr const char* name = "icu.dll";
    std::unique_ptr<std::remove_pointer_t<HMODULE>, decltype(&FreeLibrary)> library{
        LoadLibraryExA(name, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), &FreeLibrary};
    FARPROC symbol(const char* function) const { return GetProcAddress(library.get(), function); }
#else
#ifdef __APPLE__
    static constexpr const char* name = "/usr/lib/libicucore.A.dylib";
#else
    static constexpr const char* name = "libicuuc.so." U_ICU_VERSION_SHORT;
#endif
    std::unique_ptr<void, int (*)(void*)> library{dlopen(name, RTLD_NOW | RTLD_LOCAL), dlclose};
    void* symbol(const char* function) const { return dlsym(library.get(), function); }
#endif

    decltype(&u_getPropertyValueEnum) property_value_enum;
    decltype(&u_getIntPropertyValue) int_property_value;

    Icu() {
        if (library) {
            property_value_enum = reinterpret_cast<decltype(property_value_enum)>(symbol(PK_ICU_SYMBOL(u_getPropertyValueEnum)));
            int_property_value = reinterpret_cast<decltype(int_property_value)>(symbol(PK_ICU_SYMBOL(u_getIntPropertyValue)));
            if (property_value_enum && int_property_value) return;
        }
        throw std::invalid_argument(std::string("allowed_scripts requires a compatible ICU runtime (") + name + ")");
    }
};

} // namespace

std::vector<int32_t> blocked_tokens_for_scripts(
    const std::vector<std::string>& pieces,
    const std::vector<std::string>& allowed_scripts) {
    if (allowed_scripts.empty()) return {};
    static const Icu icu;
    std::vector<int32_t> scripts;
    for (const std::string& name : allowed_scripts) {
        const int32_t script = icu.property_value_enum(UCHAR_SCRIPT, name.c_str());
        if (script == UCHAR_INVALID_CODE)
            throw std::invalid_argument("unknown Unicode script: " + name);
        scripts.push_back(script);
    }

    std::vector<int32_t> ids(pieces.size());
    std::iota(ids.begin(), ids.end(), 0);
    std::vector<int32_t> blocked;
    // The tokenizer removes special tokens from the transcript. Filtering their
    // names would block a tag such as <el-GR> when only Greek is allowed.
    for (int32_t id : strip_special_tokens(pieces, ids)) {
        const std::string& piece = pieces[id];
        for (int32_t offset = 0; offset < (int32_t)piece.size();) {
            UChar32 character;
            U8_NEXT(piece.data(), offset, (int32_t)piece.size(), character);
            if (character < 0) throw std::runtime_error("model vocabulary contains invalid UTF-8");
            const int32_t script = icu.int_property_value(character, UCHAR_SCRIPT);
            // Common characters such as punctuation, digits and the SentencePiece space
            // marker (▁) serve multiple scripts. An Inherited accent follows its base letter.
            if (script == USCRIPT_COMMON || script == USCRIPT_INHERITED) continue;
            if (std::find(scripts.begin(), scripts.end(), script) == scripts.end()) {
                blocked.push_back(id);
                break;
            }
        }
    }
    return blocked;
}
}
