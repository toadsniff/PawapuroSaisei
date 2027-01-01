// Keep the upstream transfer and message logic. Do not start the save-file worker.
#include "../src/modern/librecomp/src/pi.cpp"
void reset_sram(){ save_context.save_buffer.assign(32768,char(0xff)); }
void check_sram(uint8_t *ram, unsigned pos, unsigned off,unsigned n){
 std::lock_guard lock{save_context.save_buffer_mutex};
 for(unsigned i=0;i<n;i++) if(uint8_t(save_context.save_buffer.at(off+i))!=ram[(pos+i)^3])std::_Exit(93);
}
