#pragma once

#include <atlimage.h>
#include <gdiplus.h>

namespace Screenshots
{
	ULONG ClampQuality(int quality);
	ULONG GetCompression(char compressionName);
	ULONG ClampColorDepth(int colorDepth);

	char screenshotFormat[16];
	char screenshotEncoding[16];

	ULONG jpgQuality;
	ULONG tiffCompression;
	ULONG tiffColorDepth;

	void SetExtension(char ext)
	{
		char* extension;
		switch (ext | 0x20) // toLowercase
		{
		case 'p':
			extension = "png";
			break;
		case 'j':
			extension = "jpeg";
			break;
		case 'g':
			extension = "gif";
			break;
		case 't':
			extension = "tiff";
			break;
		case 'b':
		default:
			extension = "bmp";
			break;
		}
		sprintf(screenshotFormat, "%s%s", "%s%d.", extension);
		sprintf(screenshotEncoding, "image/%s", extension);
	}

	void GetGdiplusEncoderClsid(const std::wstring& format, GUID* pGuid)
	{
		UINT nEncoders = 0;
		UINT nSize = 0;
		Gdiplus::GetImageEncodersSize(&nEncoders, &nSize);

		std::vector<BYTE> spData(nSize);
		Gdiplus::ImageCodecInfo* pImageCodecInfo = (Gdiplus::ImageCodecInfo*) & spData.front();
		Gdiplus::GetImageEncoders(nEncoders, nSize, pImageCodecInfo);
		for (UINT i = 0; i < nEncoders; i++)
		{
			if (pImageCodecInfo[i].MimeType == format) { *pGuid = pImageCodecInfo[i].Clsid;	return; }
		}
	}

	ULONG ClampQuality(int quality)
	{
		if (quality > 100L) { return 100L; }
		return quality;
	}

	Gdiplus::EncoderParameters* CreateJPGParams(ULONG* quality)
	{
		auto eParams = (Gdiplus::EncoderParameters*)malloc(sizeof(Gdiplus::EncoderParameters));
		eParams->Count = 1;

		Gdiplus::EncoderParameter* epQuality = &eParams->Parameter[0];
		epQuality->Guid = Gdiplus::EncoderQuality;
		epQuality->Type = Gdiplus::EncoderParameterValueTypeLong;
		epQuality->NumberOfValues = 1;
		epQuality->Value = quality;
		return eParams;
	}

	ULONG GetCompression(char compressionName)
	{
		switch (compressionName | 0x20)
		{
		case 'n':
			return Gdiplus::EncoderValueCompressionNone;
		case 'r':
			return Gdiplus::EncoderValueCompressionRle;
		case 'l':
		default:
			return Gdiplus::EncoderValueCompressionLZW;
		}
	}

	ULONG ClampColorDepth(int colorDepth)
	{
		if (colorDepth >= 32) { return 32; }
		while (!(colorDepth == 1 || colorDepth == 4 || colorDepth == 8 || colorDepth == 24 || colorDepth == 32))
		{
			colorDepth++;
		}
		return colorDepth;
	}

	Gdiplus::EncoderParameters* CreateTIFFParams(ULONG* compression, ULONG* colorDepth)
	{
		auto eParams = (Gdiplus::EncoderParameters*)malloc(sizeof(Gdiplus::EncoderParameters) + sizeof(Gdiplus::EncoderParameter));
		eParams->Count = 2;

		Gdiplus::EncoderParameter* epCompression = &eParams->Parameter[0];
		epCompression->Guid = Gdiplus::EncoderCompression;
		epCompression->Type = Gdiplus::EncoderParameterValueTypeLong;
		epCompression->NumberOfValues = 1;
		epCompression->Value = compression;

		Gdiplus::EncoderParameter* epColorDepth = &eParams->Parameter[1];
		epColorDepth->Guid = Gdiplus::EncoderColorDepth;
		epColorDepth->Type = Gdiplus::EncoderParameterValueTypeLong;
		epColorDepth->NumberOfValues = 1;
		epColorDepth->Value = colorDepth;

		return eParams;
	}

	void SaveBitmapToClipboard(LPBITMAPINFOHEADER bmpInfoHdr, UInt8* buffer)
	{
		if (OpenClipboard(NULL))
		{
			HANDLE gData = GlobalAlloc(GMEM_MOVEABLE, bmpInfoHdr->biSize + 3 * sizeof(RGBQUAD) + bmpInfoHdr->biSizeImage);
			BYTE* gPtr = (BYTE*)GlobalLock(gData);
			memcpy(gPtr, bmpInfoHdr, bmpInfoHdr->biSize);
			memset(gPtr + bmpInfoHdr->biSize, 0, 3 * sizeof(RGBQUAD));
			memcpy(gPtr + bmpInfoHdr->biSize + 3 * sizeof(RGBQUAD), buffer, bmpInfoHdr->biSizeImage);
			GlobalUnlock(gData);

			EmptyClipboard();
			SetClipboardData(CF_DIB, gData);
			CloseClipboard();

			GlobalFree(gData);
		}
	}

	void __stdcall SaveImage(const char* fileName, int width, int height, UInt8* buffer)
	{
		Gdiplus::GdiplusStartupInput gdiplusStartupInput;
		ULONG_PTR gdiplusToken;
		Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

		BITMAPINFOHEADER bmpInfoHdr;
		bmpInfoHdr.biSize = sizeof(BITMAPINFOHEADER);
		bmpInfoHdr.biHeight = height;
		bmpInfoHdr.biWidth = width;
		bmpInfoHdr.biPlanes = 1;
		bmpInfoHdr.biBitCount = 24;
		bmpInfoHdr.biSizeImage = height * width * 3;
		bmpInfoHdr.biCompression = BI_RGB;
		bmpInfoHdr.biClrImportant = 0;
		bmpInfoHdr.biClrUsed = 0;
		bmpInfoHdr.biXPelsPerMeter = 0;
		bmpInfoHdr.biYPelsPerMeter = 0;

		Gdiplus::Bitmap* bitmap = new Gdiplus::Bitmap((BITMAPINFO*)& bmpInfoHdr, buffer);

		const size_t length = strlen(fileName) + 1;
		wchar_t* wfileName = (wchar_t*)alloca(length * sizeof(wchar_t));
		mbstowcs(wfileName, fileName, length);

		std::wstring wstr(screenshotEncoding, screenshotEncoding + strlen(screenshotEncoding));
		CLSID encoderClsid;
		GetGdiplusEncoderClsid(wstr, &encoderClsid);

		Gdiplus::EncoderParameters* eParams = nullptr;
		switch (tolower(*(strchr(fileName, '.') + 1)))
		{
		case 'j':
			eParams = CreateJPGParams(&jpgQuality);
			break;
		case 't':
			eParams = CreateTIFFParams(&tiffCompression, &tiffColorDepth);
			break;
		}

		// save the file
		bitmap->Save(wfileName, &encoderClsid, eParams);

		if (g_bScreenshotCopyToClipboard)
		{
			SaveBitmapToClipboard(&bmpInfoHdr, buffer);
		}

		free(eParams);
		delete bitmap;
		Gdiplus::GdiplusShutdown(gdiplusToken);
	}

	__declspec(naked) void SaveImageHook()
	{
		__asm
		{
			lea eax, dword ptr ss : [esp + 0xFC] // fileName
			push esi // image data buffer
			push dword ptr ss : [esp + 0x28] // height
			push ebx // width
			push eax
			push 0x6EFF9A // retnAddr
			jmp SaveImage
		}
	}

	void InitHooks()
	{
		SetExtension(g_iScreenshotExtension);
		jpgQuality = ClampQuality(g_iScreenshotJpgQuality);
		tiffCompression = GetCompression(g_iScreenshotTiffCompression);
		tiffColorDepth = ClampColorDepth(g_iScreenshotTiffColorDepth);

		SafeWrite32(0x6EFDE8, UInt32(screenshotFormat));

		// skip opening file
		SafeWrite16(0x6EFE01, 0x2BEB);

		// skip closing file
		NopFunctionCall(0x6F0065);

		WriteRelJump(0x6EFEEE, UInt32(SaveImageHook));
	}
}