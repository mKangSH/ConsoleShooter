#pragma once

enum ConsolColor : uint8_t
{
    CC_BLACK,
    CC_DARKBLUE,
    CC_DARKGREEN,
    CC_DARKCYAN,
    CC_DARKRED,
    CC_DARKMAGENTA,
    CC_DARKYELLOW,
    CC_GRAY,
    CC_DARKGRAY,
    CC_BLUE,
    CC_GREEN,
    CC_CYAN,
    CC_RED,
    CC_MAGENTA,
    CC_YELLOW,
    CC_WHITE,
    CC_LIGHTGRAY = 7,
    CC_ORIGINAL = 7,
    CC_ORIGINALFONT = 7,
    CC_ORIGINALBG = 0
};

class ConsoleUtility
{
public:
	static void Initialize();
    static void UpdateScreenBufferInfo();
    static void Present();
	static void Cleanup();
	
public:
	static void SetCursorPosition(int16_t X, int16_t Y);
	static void SetTextColor(uint8_t BackgroundColor, uint8_t ForegroundColor);
	static void PrintAt(int16_t X, int16_t Y, const char* string);
	static void PrintVerticalSeperator(int16_t X);
	static bool CanMoveTo(int32_t X, int32_t Y, int32_t BoundingWidth, int32_t BoundingHeight);

	static int32_t GetMapWidth() { return MapWidth; }
	static int32_t GetMapHeight() { return MapHeight; }

private:
    static void CreateSwapChain();

private:
	static const int32_t ScreenWidth = 160;
	static const int32_t ScreenHeight = 60;

    static const int32_t MapWidth = 100;
	static const int32_t MapHeight = 60;

private:
	static char* FrontBuffer;
	static char* BackBuffer;

private:
	static CONSOLE_SCREEN_BUFFER_INFO ScreenBufferInfo;
	static HANDLE ConsoleHandle;
};

