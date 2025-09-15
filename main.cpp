#undef UNICODE
#include <windows.h>
#include <stdio.h>
#include "resource.h"

#pragma warning(disable : 4996)
#define DIV (1024 * 1024)

BOOL CALLBACK MainWndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hwnd, LPSTR, int) {
	DialogBox(hInstance, MAKEINTRESOURCE(IDD_MAINDIALOG), NULL, DLGPROC(MainWndProc));
	return 0;
}

void ShowInfo(HWND wnd) {

	char buf[100];
	DWORD size = 100;
	if (!GetComputerName(buf, &size)) strcpy_s(buf, "error");
	SetDlgItemText(wnd, IDC_COMPNAME, buf);

	OSVERSIONINFO ver;
	ver.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&ver);
	sprintf_s(buf, "%d.%d (build %d) %s", ver.dwMajorVersion, ver.dwMinorVersion, ver.dwBuildNumber, ver.szCSDVersion);
	SetDlgItemText(wnd, IDC_VERSION, buf);

	size = 100;
	GetUserName(buf, &size);
	SetDlgItemText(wnd, IDC_USERNAME, buf);

	MEMORYSTATUSEX statex;
	statex.dwLength = sizeof(statex);
	GlobalMemoryStatusEx(&statex);
	sprintf_s(buf, "%llu", statex.ullTotalPhys / DIV);
	SetDlgItemText(wnd, IDC_TOTALRAM, buf);
	sprintf_s(buf, "%llu", statex.ullAvailPhys / DIV);
	SetDlgItemText(wnd, IDC_FREERAM, buf);
	sprintf_s(buf, "%d", statex.dwMemoryLoad);
	SetDlgItemText(wnd, IDC_PERCENTRAM, buf);

	SYSTEMTIME lt;
	GetLocalTime(&lt);
	sprintf_s(buf, "%02d/%02d/%02d %02d:%02d:%02d", lt.wDay, lt.wMonth, lt.wYear, lt.wHour, lt.wMinute, lt.wSecond);
	SetDlgItemText(wnd, IDC_DATETIME, buf);

	DWORD m_startTime = 0;
	DWORD currentTime = GetTickCount64();

	int currentTimeDays = currentTime / 86400000;
	int currentTimeHours = (currentTime % 86400000) / 3600000;
	int currentTimeMin = (currentTime % 3600000) / 60000;
	int currentTimeSec = (currentTime % 60000) / 1000;
	sprintf_s(buf, "%d days %d hr %d min %d sec", currentTimeDays, currentTimeHours, currentTimeMin, currentTimeSec);

	SetDlgItemText(wnd, IDC_TIMEON, buf);

	HINSTANCE hInstance = GetModuleHandle(NULL);
	HBITMAP hBitmap = (HBITMAP)LoadImage(hInstance, MAKEINTRESOURCE(IDB_BITMAP), IMAGE_BITMAP, 128, 128, LR_LOADTRANSPARENT);
	HWND hImageCtrl = GetDlgItem(wnd, IDC_PICTURE);
	SendMessage(hImageCtrl, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)hBitmap);

	HICON hIcon = (HICON)LoadImage(NULL, "../CompInfo/icon.ico", IMAGE_ICON, 32, 32, LR_LOADFROMFILE);
	SendMessage(wnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon); 
	SendMessage(wnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);

}

BOOL CALLBACK MainWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
	switch (Msg) {
	case WM_INITDIALOG:
		SetTimer(hWnd, NULL, 250, NULL);
		return TRUE;
	case WM_TIMER:
		ShowInfo(hWnd);
		return TRUE;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDOK:
			DestroyWindow(hWnd);
			return TRUE;
		}
		return FALSE;
	case WM_DESTROY:
		PostQuitMessage(0);
		return TRUE;
	}
	return FALSE;
}