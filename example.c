// ____________________________
// ██▀▀█▀▀██▀▀▀▀▀▀▀█▀▀█        │   ▄▄▄                ▄▄
// ██  ▀  █▄  ▀██▄ ▀ ▄█ ▄▀▀ █  │  ▀█▄  ▄▀██ ▄█▄█ ██▀▄ ██  ▄███
// █  █ █  ▀▀  ▄█  █  █ ▀▄█ █▄ │  ▄▄█▀ ▀▄██ ██ █ ██▀  ▀█▄ ▀█▄▄
// ▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀────────┘                 ▀▀
//  Example sample
//─────────────────────────────────────────────────────────────────────────────

#include "msxgl.h" // Include MSXgl default module headers
#include "compress/pletter.h" // Include Pletter unpacker header
#include "arkos/akg_player.h" // Include Arkos AKG replayer header

//=============================================================================
// DEFINES
//=============================================================================

#define MSXGL_LOGO					"\x02\x03\x04\x05" // Characters to display for 'MSXgl' logo

#define BONUS_MAX					10 // Number of bonus to pickup before the game ends
#define SCORE_MAX					1000 // Maximum score for a single bonus pickup (decreases over time)
#define MUSIC_ADDR					(const u8*)0xD000 // Address where the music data is loaded
#define SFX_ADDR					(const u8*)0xE000 // Address where the sound effect data is loaded

enum GAME_STATE
{
	STATE_GAMEPLAY = 0,
	STATE_GAMEOVER
};

// Function prototypes (only needed if you want to use them in code before their definition)
void InitPlayer();
void InitBonus();


//=============================================================================
// CONST DATA
//=============================================================================

// Font data
#include "font/font_mgl_sample8.h" 

// Music data (generated using Arkos Tracker 3 and compressed with Pletter)
//  BaraBadaBatsu by Totta
#include "music.h" 

// SFX data
#include "sfx.h" 

// Sprite pattern data
const u8 g_SpritePattern[] =
{
	// Pattern 0: Player character
	0b00110000, // __##____
	0b00110000, // __##____
	0b00010000, // ___#____
	0b11111110, // #######_
	0b00010000, // ___#____
	0b00101000, // __#_#___
	0b01000100, // _#___#__
	0b11000110, // ##___##_

	// Pattern 1: Bonus
	0b00111100, // __####__
	0b01000010, // _#____#_
	0b10000001, // #______#_ 
	0b10000001, // #______#_ 
	0b10000001, // #______#_ 
	0b10000001, // #______#_ 
	0b01000010, // _#____#_
	0b00111100, // __####__
};


//=============================================================================
// VARIABLES
//=============================================================================

u8  g_PlayerPosX;					// Player character X coordinate
u8  g_PlayerPosY;					// Player character Y coordinate
u8  g_BonusPosX;					// Collectible bonus X coordinate
u8  g_BonusPosY;					// Collectible bonus Y coordinate
u8  g_BonusNum;						// Number of bonuses still to pickup
i16 g_TotalScore;					// Player score
i16 g_HighScore = 0;				// Player high score
i16 g_NextScore;					// Next score for bonus pcikup (decreases over time)
u8  g_GameState ;					// Current game state


//=============================================================================
// FUNCTIONS
//=============================================================================

//-----------------------------------------------------------------------------
// Initialize game variables and display
void InitGame()
{
	// Initialize game variables
	g_BonusNum = BONUS_MAX;
	g_TotalScore = 0;
	g_NextScore = SCORE_MAX;
	g_GameState = STATE_GAMEPLAY;

	// Draw screen
	VDP_FillScreen_GM1(0); // Fill the screen with pattern 0
	Print_DrawTextAt(0, 0, MSXGL_LOGO " EXAMPLE GAME");
	Print_DrawLineH(0, 1, 32);
	Print_DrawLineH(0, 22, 32);
	Print_DrawTextAt(0, 23, "Score:0"); // Reset score counter
	Print_DrawCharXAt(32 - BONUS_MAX, 23, 0x09, BONUS_MAX); // Reset bonus counter

	AKG_Play(0, MUSIC_ADDR);
	AKG_InitSFX(SFX_ADDR);

	InitPlayer();
	InitBonus();
}

//-----------------------------------------------------------------------------
// Game over screen and wait for player to restart the game
void GameOver()
{
	if (g_TotalScore > g_HighScore)
		g_HighScore = g_TotalScore;

	g_GameState = STATE_GAMEOVER;

	// Draw screen
	VDP_FillScreen_GM1(0); // Fill the screen with pattern 0
	Print_DrawTextAt(0, 0, MSXGL_LOGO " EXAMPLE GAME");
	Print_DrawLineH(0, 1, 32);
	Print_DrawTextAt(11,  8, "GAME OVER!");
	Print_DrawTextAt(11, 12, "Score:");
	Print_DrawInt(g_TotalScore);
	Print_DrawTextAt(8, 14, "High Score:");
	Print_DrawInt(g_HighScore);
	Print_DrawTextAt( 8, 22, "Press trigger...");

	VDP_DisableSpritesFrom(0); // Hide all sprites
	AKG_Stop();
}

//-----------------------------------------------------------------------------
// Initialize player position and sprite
void InitPlayer()
{
	g_PlayerPosX = 124;
	g_PlayerPosY = 92;
	VDP_SetSpriteSM1(0, g_PlayerPosX, g_PlayerPosY, 0, COLOR_CYAN);
}

//-----------------------------------------------------------------------------
// Update player position and sprite
void UpdatePlayer()
{
	VDP_SetSpritePosition(0, g_PlayerPosX, g_PlayerPosY);

	if (g_NextScore)
		g_NextScore--;
}

//-----------------------------------------------------------------------------
// Initialize bonus position and sprite
void InitBonus()
{
	g_BonusPosX = (Math_GetRandom8() & 0x1F) * 8; // X coordinate between 0 and 248
	g_BonusPosY = (Math_GetRandom8() & 0x7F) + 32; // Y coordinate between 32 and 159
	VDP_SetSpriteSM1(1, g_BonusPosX, g_BonusPosY, 1, COLOR_LIGHT_RED);
}

//-----------------------------------------------------------------------------
// Check collision between player and bonus
void CheckCollision()
{
	// Check if the player character and the bonus are overlapping
	if ((g_PlayerPosX < g_BonusPosX + 8) && (g_PlayerPosX + 8 > g_BonusPosX) &&
		(g_PlayerPosY < g_BonusPosY + 8) && (g_PlayerPosY + 8 > g_BonusPosY))
	{
		g_TotalScore += g_NextScore;
		g_BonusNum--; // Decrease the number of bonuses still to pickup
		AKG_PlaySFX(0, ARKOS_CHANNEL_C, 0); // Play sound effect
	
		if (g_BonusNum == 0) // Game over, restart the game
		{
			GameOver();
		}
		else // Continue the game
		{
			g_NextScore = SCORE_MAX;

			Print_DrawCharAt(31 - g_BonusNum, 23, 0x0A);
			Print_DrawIntAt(6, 23, g_TotalScore); // Update score on screen
			
			InitBonus(); // Reinitialize bonus position
		}
	}
}

//-----------------------------------------------------------------------------
// Program entry point
void UpdateInput()
{
	// Get input from keyboard and joystick
	u8 raw8 = Keyboard_Read(8); // Read the keyboard raw 8 (space and arrow keys)
	u8 joy = Joystick_Read(JOY_PORT_1); // Read the joystick in port 1

	// Handle horizontal player movement
	if (IS_KEY_PRESSED(raw8, KEY_LEFT) || IS_JOY_PRESSED(joy, JOY_INPUT_DIR_LEFT))
		g_PlayerPosX--;
	else if (IS_KEY_PRESSED(raw8, KEY_RIGHT) || IS_JOY_PRESSED(joy, JOY_INPUT_DIR_RIGHT))
		g_PlayerPosX++;

	// Handle vertical player movement
	if (IS_KEY_PRESSED(raw8, KEY_UP) || IS_JOY_PRESSED(joy, JOY_INPUT_DIR_UP))
		g_PlayerPosY--;
	else if (IS_KEY_PRESSED(raw8, KEY_DOWN) || IS_JOY_PRESSED(joy, JOY_INPUT_DIR_DOWN))
		g_PlayerPosY++;
}

//-----------------------------------------------------------------------------
// Program entry point
void main()
{
	// Initialize screen
	VDP_SetMode(VDP_MODE_SCREEN1); // Set screen mode 1 (32x24 tiles of 8x8 pixels and 2 colors)
	VDP_SetColor(COLOR_DARK_BLUE); // Set border color
	VDP_ClearVRAM(); // Fill the whole VRAM with '0'

	// Initialize sprite
	VDP_SetSpriteFlag(VDP_SPRITE_SIZE_8 + VDP_SPRITE_SCALE_1); // Set sprite size to 8x8 pixels
	VDP_LoadSpritePattern(g_SpritePattern, 0, 2); // Load sprite pattern to VRAM at index 0

	// Initialize font
	Print_SetTextFont(g_Font_MGL_Sample8, 0); // Load the font data to VRAM and initialize the Print module
	Print_SetColor(COLOR_WHITE, COLOR_DARK_BLUE); // Set text color to white and background color to blue

	// Initialize audio
	Pletter_Unpack(g_MusicData, MUSIC_ADDR); // Unpack music data
	Pletter_Unpack(g_SFXData, SFX_ADDR); // Unpack sound effect data

	InitGame();

	// Gameplay main loop
	while(!Keyboard_IsKeyPressed(KEY_ESC))
	{
		Halt(); // Wait for next frame (v-synch)
		AKG_Update(); // Update music player

		if (g_GameState == STATE_GAMEPLAY)
		{
			UpdateInput();
			UpdatePlayer();
			CheckCollision();
		}
		else if (g_GameState == STATE_GAMEOVER)
		{
			// Wait for player to press space or joystick button A
			if (Keyboard_IsKeyPressed(KEY_SPACE) || IS_JOY_PRESSED(Joystick_Read(JOY_PORT_1), JOY_INPUT_TRIGGER_A))
				InitGame(); // Restart the game
		}
	}
}