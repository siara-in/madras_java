// make_fixture.cpp -- writes a small, real .mdsi file for end-to-end testing
// of the JNI layer, using madras::dv1::mdsi_writer.
// Usage: make_fixture [out_file]  (default: fixture.mdsi)
#include <cstdio>
#include <cstring>
#include <vector>
#include "madras/dv1/common.hpp"
#include "madras/dv1/builder/mdsi_writer.hpp"

using namespace madras::dv1;

int main(int argc, char *argv[]) {
    const char *out_file = argc > 1 ? argv[1] : "fixture.mdsi";

    // 3 columns: id (INT, PK), name (TEXT, trie-indexed), score (DOUBLE)
    const char *names = "fixture,id,name,score";
    char col_types[4]    = { MST_INT, MST_TEXT, MST_DECV, '\0' };
    char col_encodings[4] = { 't', 'T', 'v', '\0' }; // id: trie (PK), name: trie-2way (col_trie_map lookup), score: plain

    mdsi_schema schema;
    schema.column_names = names;
    schema.types = col_types;
    schema.encodings = col_encodings;
    schema.configs = "000";
    schema.pk_col_count = 1;
    mdsi_writer writer(out_file, schema, mdsi_writer_opts());

    int32_t ids[5]     = {1, 2, 3, 4, 5};
    double scores[5]   = {1.5, 2.5, 3.5, 4.5, 5.5};
    const char *names_arr[5] = {"Alice", "Bob", "Carol", "Dave", "John"};
    const uint64_t rec_count = 5;

    uint64_t valid_all = ~0ULL;

    writer.append_column_data(0, ids, &valid_all, 5);

    std::vector<db_string_t> name_views;
    for (int i = 0; i < 5; i++) name_views.emplace_back(names_arr[i], (uint32_t) strlen(names_arr[i]));
    writer.append_column_data(1, name_views.data(), &valid_all, 5);

    writer.append_column_data(2, scores, &valid_all, 5);

    // the primary key (id) is composed from its column by the writer
    if (!writer.finish())
        return 1;
    printf("Fixture written: %s (%llu rows)\n", out_file, (unsigned long long) rec_count);
    return 0;
}
