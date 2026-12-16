#include "embedded_buffer.h"

#include <assert.h>

int main(void)
{
    const unsigned char binary[] = {0x41U, 0x00U, 0x42U, 0x00U};
    const unsigned char needle[] = {0x00U, 0x42U};
    const unsigned char empty[] = {0U};
    unsigned char destination[8] = {0U};
    unsigned char small_destination[] = {0x58U, 0x59U};
    unsigned char overlap[] = {0x41U, 0x00U, 0x42U, 0x43U, 0x00U};
    size_t offset = 99U;
    size_t new_length = 99U;
    int comparison = 99;

    assert(emb_buffer_copy(
               destination, sizeof destination, binary, sizeof binary) ==
           EMB_BUFFER_OK);
    assert(destination[0] == 0x41U);
    assert(destination[1] == 0x00U);
    assert(destination[2] == 0x42U);
    assert(destination[3] == 0x00U);

    assert(emb_buffer_copy(
               small_destination, sizeof small_destination, binary,
               sizeof binary) == EMB_BUFFER_INSUFFICIENT_CAPACITY);
    assert(small_destination[0] == 0x58U);
    assert(small_destination[1] == 0x59U);

    assert(emb_buffer_append(
               destination, sizeof binary, sizeof destination,
               needle, sizeof needle, &new_length) == EMB_BUFFER_OK);
    assert(new_length == 6U);
    assert(destination[4] == 0x00U);
    assert(destination[5] == 0x42U);

    new_length = 99U;
    assert(emb_buffer_append(
               destination, 6U, sizeof destination,
               binary, sizeof binary, &new_length) ==
           EMB_BUFFER_INSUFFICIENT_CAPACITY);
    assert(new_length == 99U);
    assert(destination[4] == 0x00U);
    assert(destination[5] == 0x42U);

    assert(emb_buffer_compare(
               binary, sizeof binary, destination, sizeof binary,
               &comparison) == EMB_BUFFER_OK);
    assert(comparison == 0);

    assert(emb_buffer_find(
               binary, sizeof binary, needle, sizeof needle, &offset) ==
           EMB_BUFFER_OK);
    assert(offset == 1U);

    offset = 99U;
    assert(emb_buffer_find_byte(
               binary, sizeof binary, 0x00U, &offset) == EMB_BUFFER_OK);
    assert(offset == 1U);

    assert(emb_buffer_find(
               binary, sizeof binary, empty, 0U, &offset) == EMB_BUFFER_OK);
    assert(offset == 0U);
    offset = 99U;
    assert(emb_buffer_find_byte(
               binary, sizeof binary, 0x7FU, &offset) == EMB_BUFFER_NOT_FOUND);
    assert(offset == 99U);

    assert(emb_buffer_copy(NULL, 0U, NULL, 0U) == EMB_BUFFER_OK);
    assert(emb_buffer_compare(NULL, 0U, NULL, 0U, &comparison) ==
           EMB_BUFFER_OK);
    assert(comparison == 0);
    assert(emb_buffer_find(NULL, 0U, NULL, 0U, &offset) == EMB_BUFFER_OK);
    assert(offset == 0U);
    assert(emb_buffer_find_byte(NULL, 0U, 0x00U, &offset) ==
           EMB_BUFFER_NOT_FOUND);

    assert(emb_buffer_copy(NULL, 1U, binary, 1U) ==
           EMB_BUFFER_INVALID_ARGUMENT);
    assert(emb_buffer_append(
               destination, sizeof destination + 1U, sizeof destination,
               NULL, 0U, &new_length) == EMB_BUFFER_INVALID_ARGUMENT);

    assert(emb_buffer_copy(overlap, sizeof overlap, overlap + 1U, 3U) ==
           EMB_BUFFER_OK);
    assert(overlap[0] == 0x00U);
    assert(overlap[1] == 0x42U);
    assert(overlap[2] == 0x43U);

    return 0;
}
