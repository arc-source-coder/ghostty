#include <simdutf.h>

extern "C" {

// Decode the UTF-8 in input into output up to its first ill-formed or
// incomplete sequence, if any. Returns the number of bytes consumed and
// writes the number of decoded characters into output_count.
size_t ghostty_simd_decode_utf8(const uint8_t* input,
                                size_t count,
                                char32_t* output,
                                size_t* output_count) {
  // Find the error first with the read-only validator, which is several
  // times cheaper than converting, so the valid prefix is decoded once.
  const char* in = reinterpret_cast<const char*>(input);
  auto r = simdutf::validate_utf8_with_errors(in, count);
  *output_count = simdutf::convert_valid_utf8_to_utf32(in, r.count, output);
  return r.count;
}

}  // extern "C"
