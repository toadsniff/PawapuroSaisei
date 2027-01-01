#pragma once
#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
static LRESULT CALLBACK demo_messages(HWND window,UINT msg,WPARAM w,LPARAM l){
 if(msg==WM_CLOSE || (msg==WM_KEYDOWN && w==VK_ESCAPE)){
  puts("CLOSED"); std::_Exit(0);
 }
 return DefWindowProcW(window,msg,w,l);
}
static void view_frame(uint8_t *ram,unsigned vi){
 if(!getenv("PP6_VIEW"))return;
 static HWND handle;
 static uint32_t rgb[320*240];
 if(!handle){
  WNDCLASSW cls{};
  cls.hInstance=GetModuleHandleW(nullptr);
  cls.hCursor=LoadCursorW(nullptr,MAKEINTRESOURCEW(32512));
  cls.lpszClassName=L"PP6DevelopmentView";cls.lpfnWndProc=demo_messages;
  if(!RegisterClassW(&cls))std::_Exit(105);
  DWORD style=WS_OVERLAPPEDWINDOW&~WS_MAXIMIZEBOX&~WS_THICKFRAME;
  int scale=(GetSystemMetrics(SM_CYSCREEN)>820&&GetSystemMetrics(SM_CXSCREEN)>980)?3:2;
  RECT bounds{0,0,320*scale,240*scale};
  AdjustWindowRect(&bounds,style,FALSE);
  handle=CreateWindowExW(0,cls.lpszClassName,L"PawapuroSaisei 6  |  Development preview",style|WS_VISIBLE,CW_USEDEFAULT,CW_USEDEFAULT,bounds.right-bounds.left,bounds.bottom-bounds.top,nullptr,nullptr,cls.hInstance,nullptr);
  if(!handle)std::_Exit(106);
  puts("VIEW Windows GDI");
 }
 MSG event;
 while(PeekMessageW(&event,nullptr,0,0,PM_REMOVE)){
  TranslateMessage(&event);DispatchMessageW(&event);
 }
 auto key=[](int code){return GetForegroundWindow()==handle && (GetAsyncKeyState(code)&0x8000);};
 held=(key('Z')<<15)|(key('X')<<14)|(key('C')<<13)|(key(VK_RETURN)<<12)|
      (key(VK_UP)<<11)|(key(VK_DOWN)<<10)|(key(VK_LEFT)<<9)|(key(VK_RIGHT)<<8)|
      (key('Q')<<5)|(key('E')<<4)|(key('I')<<3)|(key('K')<<2)|(key('J')<<1)|key('L');
 axis_x=key('D')-key('A');axis_y=key('W')-key('S');
 unsigned addr=vi&0x1fffffffu;
 if(addr!=0x38f800 && addr!=0x3b5000 && addr!=0x3da800)return;
 const auto src=reinterpret_cast<const uint16_t*>(ram+addr);
 for(unsigned i=0;i<320*240;i++){
  unsigned c=src[i^1];
  rgb[i]=(((c>>11)*255/31)<<16)|((((c>>6)&31)*255/31)<<8)|(((c>>1)&31)*255/31);
 }
 BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
 info.bmiHeader.biWidth=320; info.bmiHeader.biHeight=-240;
 info.bmiHeader.biPlanes=1; info.bmiHeader.biBitCount=32; info.bmiHeader.biCompression=BI_RGB;
 RECT size{}; GetClientRect(handle,&size);HDC dc=GetDC(handle);
 if(!dc)std::_Exit(107);
 SetStretchBltMode(dc,COLORONCOLOR);
 int result=StretchDIBits(dc,0,0,size.right,size.bottom,0,0,320,240,rgb,&info,DIB_RGB_COLORS,SRCCOPY);
 ReleaseDC(handle,dc);
 if(!result||result==GDI_ERROR)std::_Exit(108);
 static bool first=true;if(first){printf("PRESENT %08x\n",addr);first=false;}
}
#include <commdlg.h>
#include <bcrypt.h>
#include <filesystem>
#include <fstream>
static bool select_game(int argc,wchar_t **argv,std::vector<uint8_t> &image){
 wchar_t filename[32768]={};
 if(argc==1){
  OPENFILENAMEW dlg{};dlg.lStructSize=sizeof(dlg);
  dlg.lpstrFile=filename;dlg.nMaxFile=32768;
  dlg.lpstrTitle=L"Select your Japanese revision 0 cartridge image";
  dlg.lpstrFilter=L"N64 big-endian cartridge image\0*.z64\0\0";
  dlg.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
  if(!GetOpenFileNameW(&dlg))return false;
 }
 std::ifstream file(std::filesystem::path(argc>1?argv[1]:filename),std::ios::binary);
 unsigned char digest[32]={};
 bool ok=file.read((char*)image.data(),image.size()) && file.peek()==EOF &&
         BCryptHash(BCRYPT_SHA256_ALG_HANDLE,nullptr,0,image.data(),(ULONG)image.size(),digest,32)==0;
 char hex[65];
 for(int j=0;j<32;j++)snprintf(hex+2*j,3,"%02x",digest[j]);
 if(!ok||strcmp(hex,"a1bfce91126b3792567a1d1a66c40e08e7eabc3d0ccce2920253118d9ac0be8f")){
  MessageBoxW(nullptr,L"Please select your unmodified Japanese revision 0 .z64 image of game 6.",L"Unexpected cartridge",MB_OK|MB_ICONWARNING);return false;
 }
 return true;
}
