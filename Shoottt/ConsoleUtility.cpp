#include "pch.h"
#include <string>
#include "ConsoleUtility.h"

HANDLE ConsoleUtility::ConsoleHandle = INVALID_HANDLE_VALUE;
CONSOLE_SCREEN_BUFFER_INFO ConsoleUtility::ScreenBufferInfo = { 0 };
char* ConsoleUtility::FrontBuffer = nullptr;
char* ConsoleUtility::BackBuffer = nullptr;

void ConsoleUtility::Initialize()
{
	// 콘솔 출력 핸들
	ConsoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
	assert(ConsoleHandle != INVALID_HANDLE_VALUE);

	// 커서 숨기기
	CONSOLE_CURSOR_INFO cursorInfo = { 0 };
	cursorInfo.dwSize = 1;
	cursorInfo.bVisible = 0;
	SetConsoleCursorInfo(ConsoleHandle, &cursorInfo);

	// 콘솔 입력 핸들
	HANDLE inputHandle = GetStdHandle(STD_INPUT_HANDLE);
	assert(inputHandle != INVALID_HANDLE_VALUE);

	// 마우스 입력 및 퀵 에디트 모드 비활성화 (렌더링 멈춤 현상 방지)
	DWORD mode = 0;
	GetConsoleMode(inputHandle, &mode);
	mode &= ~ENABLE_MOUSE_INPUT;
	mode &= ~ENABLE_QUICK_EDIT_MODE;
	SetConsoleMode(inputHandle, mode);

	// 콘솔 창 크기 조절
	std::string systemCommand = "mode con cols=" + std::to_string(ScreenWidth) + " lines=" + std::to_string(ScreenHeight);
	system(systemCommand.c_str());

	CreateSwapChain();
}

void ConsoleUtility::UpdateScreenBufferInfo()
{
	GetConsoleScreenBufferInfo(ConsoleHandle, &ScreenBufferInfo);
}

void ConsoleUtility::Present()
{
	for (int32_t y = 0; y < ScreenHeight; ++y)
	{
		for (int32_t x = 0; x < ScreenWidth; ++x)
		{
			if (BackBuffer[y * ScreenWidth + x] == NULL)
			{
				printf(" ");
			}
			else
			{
				printf("%c", BackBuffer[y * ScreenWidth + x]);
			}
		}
	}

	std::swap(FrontBuffer, BackBuffer);

	for (int32_t i = 0; i < ScreenWidth * ScreenHeight; ++i)
	{
		BackBuffer[i] = ' ';
	}

	SetCursorPosition(0, 0);
}

void ConsoleUtility::Cleanup()
{
	if (FrontBuffer)
	{
		delete[] FrontBuffer;
		FrontBuffer = nullptr;
	}

	if (BackBuffer)
	{
		delete[] BackBuffer;
		BackBuffer = nullptr;
	}
}

void ConsoleUtility::SetCursorPosition(int16_t X, int16_t Y)
{
	SetConsoleCursorPosition(ConsoleHandle, { X, Y });
}

void ConsoleUtility::SetTextColor(uint8_t BackgroundColor, uint8_t ForegroundColor)
{
	WORD ColorAttribute = (BackgroundColor << 4) | (ForegroundColor);
	SetConsoleTextAttribute(ConsoleHandle, ColorAttribute);
}

void ConsoleUtility::PrintAt(int16_t X, int16_t Y, const char* string)
{
	int XPos = X;
	size_t length = strlen(string);
	for (size_t i = 0; i < length; ++i)
	{
		XPos++;

		if (string[i] == '\n')
		{
			XPos = X;
			++Y;
			continue;
		}

		BackBuffer[Y * ScreenWidth + XPos] = string[i];
	}
}

void ConsoleUtility::PrintVerticalSeperator(int16_t X)
{
	for (int32_t y = 0; y < ScreenHeight; ++y)
	{
		BackBuffer[y * ScreenWidth + X] = '|';
	}
}

void ConsoleUtility::CreateSwapChain()
{
	FrontBuffer = new char[ScreenWidth * ScreenHeight]; \
	ZeroMemory(FrontBuffer, ScreenWidth * ScreenHeight);

	BackBuffer = new char[ScreenWidth * ScreenHeight];
	ZeroMemory(BackBuffer, ScreenWidth * ScreenHeight);
}
