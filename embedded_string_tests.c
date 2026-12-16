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
    int comparison = 99;

    assert(emb_string_find(bytes, sizeof bytes, needle, sizeof needle, &offset) == EMB_STRING_OK);
    assert(offset == 2U);

    offset = 99U;
    assert(emb_string_find(bytes, 2U, needle, sizeof needle, &offset) == EMB_STRING_NOT_FOUND);
    assert(offset == 99U);

    assert(emb_string_find(bytes, sizeof bytes, empty, 0U, &offset) == EMB_STRING_OK);
    assert(offset == 0U);

    assert(emb_string_find(NULL, 0U, empty, 0U, &offset) == EMB_STRING_INVALID_ARGUMENT);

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

    return 0;
}
