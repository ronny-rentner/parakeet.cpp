#include "script_filter.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

static int failures = 0;

static void check(const char* name, const std::vector<int32_t>& actual, const std::vector<int32_t>& expected) {
    if (actual != expected) {
        std::fprintf(stderr, "FAIL: %s\n", name);
        ++failures;
    }
}

int main(int argc, char** argv) {
    const std::vector<std::string> pieces = {
        "▁Co", "▁Со", "▁λόγος", "▁Straße", "▁e\u0301",
        "123!", "▁", "<unk>", "<el-GR>", "▁aб", "▁и\u0301",
    };
    check("An empty script list keeps every token",
          pk::blocked_tokens_for_scripts(pieces, {}), {});
    if (argc == 2 && std::string(argv[1]) == "--without-icu") {
        try {
            pk::blocked_tokens_for_scripts(pieces, {"Latin"});
            std::fprintf(stderr, "FAIL: a filtered request succeeded without ICU\n");
            return 1;
        } catch (const std::invalid_argument& e) {
            if (std::string(e.what()).find("allowed_scripts requires a compatible ICU runtime") != 0) {
                std::fprintf(stderr, "FAIL: unexpected error: %s\n", e.what());
                return 1;
            }
        }
        check("Unfiltered requests still work after an ICU error",
              pk::blocked_tokens_for_scripts(pieces, {}), {});
        return failures ? 1 : 0;
    }
    check("Latin keeps accents and rejects Cyrillic look-alikes and mixed tokens",
          pk::blocked_tokens_for_scripts(pieces, {"Latin"}), {1, 2, 9, 10});
    check("Greek is selectable",
          pk::blocked_tokens_for_scripts(pieces, {"Greek"}), {0, 1, 3, 4, 9, 10});
    check("Cyrillic is selectable",
          pk::blocked_tokens_for_scripts(pieces, {"Cyrillic"}), {0, 2, 3, 4, 9});
    check("Multiple scripts allow mixed tokens",
          pk::blocked_tokens_for_scripts(pieces, {"Latin", "Cyrillic"}), {2});
    check("All requested scripts remain available",
          pk::blocked_tokens_for_scripts(pieces, {"Latin", "Greek", "Cyrillic"}), {});
    check("Unicode script aliases work",
          pk::blocked_tokens_for_scripts(pieces, {"Latn"}), {1, 2, 9, 10});
    try {
        pk::blocked_tokens_for_scripts(pieces, {"not-a-script"});
        std::fprintf(stderr, "FAIL: unknown script accepted\n");
        ++failures;
    } catch (const std::invalid_argument&) {
        // Unknown request values must be rejected.
    }
    if (!failures) std::puts("test_script_filter: OK");
    return failures ? 1 : 0;
}
