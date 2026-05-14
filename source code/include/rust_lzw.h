#ifndef RUSR_LZW_H
#define RUSR_LZW_H

#include <cstdint>
extern "C" {
class LZWEntry;
void LZW_new(LZWEntry* lzw_entry,const uint8_t* _buffer,const uint8_t lzw_minimum_code_size,const std::size_t local_flag_byte,const std::size_t buffer_size,uint8_t* _img_ptrw,const uint8_t color_table[768]);
void decode(LZWEntry* lzw_entry);
}
#endif