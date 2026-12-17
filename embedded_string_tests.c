#include "embedded_string.h"

#include <assert.h>

int main(void)
{
    const char bytes[] = {'a', 'b', 'c', 'd', 'e'};
    const char needle[] = {'c', 'd'};
    const char empty[] = "";
    const char word[] = "embedded";
    const char same_word[] = {'e', 'm', 'b', 'e', 'd', 'd', 'e', 'd', '\0'};
    const char unterminated[] = {'n', 'o'};
    char destination[12] = "safe";
    char short_destination[5] = "keep";
    size_t offset = 99U;
    size_t length = 99U;
    int8_t comparison = 99;

    assert(emb_string_find(bytes, sizeof bytes, needle, sizeof needle, &offset) == EMB_STRING_OK);
    assert(offset == 2U);

    offset = 99U;
    assert(emb_string_find(bytes, 2U, needle, sizeof needle, &offset) == EMB_STRING_NOT_FOUND);
    assert(offset == 99U);

    assert(emb_string_find(bytes, sizeof bytes, empty, 0U, &offset) == EMB_STRING_OK);
    assert(offset == 0U);

    assert(emb_string_find(NULL, 0U, empty, 0U, &offset) == EMB_STRING_INVALID_ARGUMENT);
    assert(emb_string_find_char(bytes, sizeof bytes, 'd', &offset) == EMB_STRING_OK);
    assert(offset == 3U);
    offset = 99U;
    assert(emb_string_find_char(bytes, sizeof bytes, 'z', &offset) == EMB_STRING_NOT_FOUND);
    assert(offset == 99U);
    assert(emb_string_find_char(NULL, 0U, 'z', &offset) == EMB_STRING_INVALID_ARGUMENT);

    assert(emb_string_starts_with(word, sizeof word - 1U, "embed", 5U) == EMB_STRING_OK);
    assert(emb_string_starts_with(word, sizeof word - 1U, "inside", 6U) == EMB_STRING_NOT_FOUND);
    assert(emb_string_starts_with(word, sizeof word - 1U, empty, 0U) == EMB_STRING_OK);
    assert(emb_string_starts_with(NULL, 0U, empty, 0U) == EMB_STRING_INVALID_ARGUMENT);
    assert(emb_string_ends_with(word, sizeof word - 1U, "ded", 3U) == EMB_STRING_OK);
    assert(emb_string_ends_with(word, sizeof word - 1U, "embed", 5U) == EMB_STRING_NOT_FOUND);
    assert(emb_string_ends_with(word, sizeof word - 1U, empty, 0U) == EMB_STRING_OK);
    assert(emb_string_ends_with(NULL, 0U, empty, 0U) == EMB_STRING_INVALID_ARGUMENT);

    assert(emb_string_length(word, sizeof word, &length) == EMB_STRING_OK);
    assert(length == sizeof word - 1U);
    length = 99U;
    assert(emb_string_length(unterminated, sizeof unterminated, &length) == EMB_STRING_NOT_TERMINATED);
    assert(length == 99U);

    assert(emb_string_compare(
               word, sizeof word, same_word, sizeof same_word, &comparison) == EMB_STRING_OK);
    assert(comparison == 0);
    assert(emb_string_compare(
               word, sizeof word, unterminated, sizeof unterminated, &comparison) == EMB_STRING_NOT_TERMINATED);

    assert(emb_string_copy(
               destination, sizeof destination, word, sizeof word) == EMB_STRING_OK);
    assert(destination[0] == 'e');
    assert(destination[sizeof word - 1U] == '\0');
    assert(emb_string_append(
               destination, sizeof destination, "!", sizeof "!") == EMB_STRING_OK);
    assert(destination[sizeof word - 1U] == '!');
    assert(destination[sizeof word] == '\0');

    assert(emb_string_copy(
               short_destination, sizeof short_destination, word, sizeof word) == EMB_STRING_INSUFFICIENT_CAPACITY);
    assert(short_destination[0] == 'k');
    assert(emb_string_append(
               short_destination, sizeof short_destination, "!", sizeof "!") == EMB_STRING_INSUFFICIENT_CAPACITY);
    assert(short_destination[sizeof short_destination - 1U] == '\0');

    char copy_destination[4] = "old";
    assert(emb_string_copy(copy_destination, sizeof copy_destination, unterminated, sizeof unterminated) == EMB_STRING_NOT_TERMINATED);
    assert(copy_destination[0] == 'o');

    char overlap[] = "abcdef";
    assert(emb_string_copy(
               overlap, sizeof overlap,
               overlap + 2U, 5U) == EMB_STRING_OK);
    assert(overlap[0] == 'c');
    assert(overlap[1] == 'd');
    assert(overlap[2] == 'e');
    assert(overlap[3] == 'f');
    assert(overlap[4] == '\0');

    return 0;
}
