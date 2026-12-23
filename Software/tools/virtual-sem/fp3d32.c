/* fp3d32.dll with the function names of the FlashPoint 3D driver library. Every function returns 0 and does nothing,
 so there is no live picture. JEOL's main window needs the file to finish its start. Argument sizes: read from the original library. */
__declspec(dllexport) int __stdcall FPV_AutoWindow(int a0, int a1, int a2, int a3, int a4, int a5) { return 0; }
__declspec(dllexport) int __stdcall FPV_AutoWindowInfo(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_CheckSwitch(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_Cleanup(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_ClearIRQ(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_ClosePrivateProfileString(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_ConvertPixel(int a0, int a1, int a2, int a3, int a4, int a5) { return 0; }
__declspec(dllexport) int __stdcall FPV_CopyVGARect(int a0, int a1, int a2, int a3, int a4, int a5, int a6) { return 0; }
__declspec(dllexport) int __stdcall FPV_EnableIRQ(int a0, int a1, int a2, int a3) { return 0; }
__declspec(dllexport) int __stdcall FPV_EnableVideoMask(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_FileResInfo(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetFieldType(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetI2CReg(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetIRQNumber(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetKeyMode(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetKeyValue(int a0, int a1, int a2, int a3, int a4, int a5, int a6) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetLiveStatus(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetMiscParm(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetMiscReg(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetOvlPos(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetPrivateProfileString(int a0, int a1, int a2, int a3, int a4, int a5) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetSTVideoAdjustments(int a0, int a1, int a2) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetVGAMode(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetVersionInfo(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetVideoAdjustments(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetVideoRect(int a0, int a1, int a2, int a3, int a4) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetVideoSource(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetVideoStandard(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetVideoType(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetXDelay(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_GetYDelay(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_Init(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_LoadConfig(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_LoadFile(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7) { return 0; }
__declspec(dllexport) int __stdcall FPV_Locate(void) { return 0; }
__declspec(dllexport) int __stdcall FPV_MaskDraw(int a0, int a1, int a2, int a3, int a4, int a5, int a6) { return 0; }
__declspec(dllexport) int __stdcall FPV_OpenPrivateProfileString(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_OvlInit(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_ReadSerialBytes(int a0, int a1, int a2) { return 0; }
__declspec(dllexport) int __stdcall FPV_SaveConfigToEEPROM(int a0, int a1, int a2, int a3) { return 0; }
__declspec(dllexport) int __stdcall FPV_SaveFile(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) { return 0; }
__declspec(dllexport) int __stdcall FPV_ScreenToDIB(int a0, int a1, int a2, int a3, int a4, int a5) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetAcqRect(int a0, int a1, int a2, int a3) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetBoardConfig(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetCameraType(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetCaptureBuffer(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetI2CReg(int a0, int a1, int a2) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetInputOffset(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetInputWindow(int a0, int a1, int a2, int a3) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetIrisLevel(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetKeyMode(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetKeyValue(int a0, int a1, int a2, int a3, int a4, int a5, int a6) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetMaskDelay(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetMiscParm(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetMiscReg(int a0, int a1, int a2) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetOvlPos(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetPalette(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetVGAPixel(int a0, int a1, int a2) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetVGARect(int a0, int a1, int a2, int a3, int a4) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetVideoAdjustments(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetVideoConfig(int a0, int a1, int a2, int a3) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetVideoMask(int a0, int a1, int a2, int a3, int a4, int a5) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetVideoWindow(int a0, int a1, int a2, int a3, int a4) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetXYDelay(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_SetupSerial(int a0, int a1, int a2, int a3, int a4, int a5) { return 0; }
__declspec(dllexport) int __stdcall FPV_VideoGrab(int a0, int a1, int a2, int a3) { return 0; }
__declspec(dllexport) int __stdcall FPV_VideoLive(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_VideoOffscreen(int a0, int a1, int a2, int a3) { return 0; }
__declspec(dllexport) int __stdcall FPV_VideoOutput(int a0, int a1) { return 0; }
__declspec(dllexport) int __stdcall FPV_WaitFieldType(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_WaitHSync(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_WaitMS(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_WaitVSync(int a0) { return 0; }
__declspec(dllexport) int __stdcall FPV_WritePrivateProfileString(int a0, int a1, int a2, int a3) { return 0; }
__declspec(dllexport) int __stdcall FPV_WriteSerialBytes(int a0, int a1, int a2) { return 0; }
int __stdcall DllMain(int a, int b, int c) { return 1; }
