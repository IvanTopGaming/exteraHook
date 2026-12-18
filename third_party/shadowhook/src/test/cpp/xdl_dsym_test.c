#include "../../main/cpp/third_party/xdl/xdl.c"

int main(void) {
  static const struct {
    char name[32];
    unsigned char type;
  } entries[] = {
      {"single.llvm.123", STT_NOTYPE},
      {"dollar$stub", STT_NOTYPE},
      {"mixed.llvm.1", STT_NOTYPE},
      {"mixed.__uniq.42", STT_FUNC},
      {"mixed.llvm.2", STT_FUNC},
      {"exact.cold", STT_NOTYPE},
      {"exact.llvm.1", STT_FUNC},
      {"exact", STT_FUNC},
      {"split.cold.1", STT_NOTYPE},
      {"split.llvm.1.part.0", STT_NOTYPE},
      {"first.part", STT_NOTYPE},
      {"first.__uniq.42", STT_NOTYPE},
      {"first.llvm.2", STT_NOTYPE},
      {"near.colder", STT_NOTYPE},
      {"other.partial", STT_NOTYPE},
      {"only.cold", STT_NOTYPE},
      {"typed.llvm.3", STT_FUNC},
      {"typed.llvm.4", STT_NOTYPE},
      {"chain.llvm.1.__uniq.2", STT_NOTYPE},
      {"chain.llvm.1", STT_NOTYPE},
  };
  static const struct {
    const char *lookup;
    const char *expected;
  } cases[] = {
      {"single", "single.llvm.123"},
      {"dollar", "dollar$stub"},
      {"mixed", "mixed.__uniq.42"},
      {"exact", "exact"},
      {"exact.cold", "exact.cold"},
      {"split", NULL},
      {"first", "first.__uniq.42"},
      {"near", "near.colder"},
      {"other", "other.partial"},
      {"only", NULL},
      {"typed", "typed.llvm.3"},
      {"chain", "chain.llvm.1.__uniq.2"},
      {"chain.llvm.1", "chain.llvm.1"},
      {"missing", NULL},
  };

  enum { count = sizeof(entries) / sizeof(entries[0]) };
  ElfW(Sym) symbols[count] = {0};
  char names[count][sizeof(entries[0].name)];
  for (size_t i = 0; i < count; ++i) {
    memcpy(names[i], entries[i].name, sizeof(names[i]));
    symbols[i].st_name = i * sizeof(names[i]);
    symbols[i].st_info = entries[i].type;
    symbols[i].st_shndx = 1;
    symbols[i].st_value = (uintptr_t)names[i];
    symbols[i].st_size = strlen(names[i]) + 1;
  }
  xdl_t handle = {.symtab_loaded = true, .symtab = symbols, .symtab_cnt = count,
                  .strtab = (char *)names, .strtab_sz = sizeof(names)};
  int failures = 0;
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
    size_t size = SIZE_MAX;
    const char *result = xdl_dsym(&handle, cases[i].lookup, &size);
    const char *expected = cases[i].expected;
    if (expected == NULL && result == NULL && size == 0) continue;
    if (expected && result && !strcmp(result, expected) && size == strlen(expected) + 1) continue;
    fprintf(stderr, "%s: expected %s, got %s (size %zu)\n", cases[i].lookup, expected ? expected : "NULL",
            result ? result : "NULL", size);
    ++failures;
  }
  printf("%zu cases, %d failures\n", sizeof(cases) / sizeof(cases[0]), failures);
  return failures != 0;
}
