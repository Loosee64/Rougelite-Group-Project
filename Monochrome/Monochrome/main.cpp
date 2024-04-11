/// <summary>
/// Monochrome prototype
/// IDAD/Games Games Design Big Project 2024
/// 
/// @author Cialan Patterson (C00297034)
/// @author Stephen Arthur (C00295678)
/// @author Kacie Franklin (C00299407) 
/// @author RoBert McGregor (C00302210)
/// @date April 2024
/// </summary>

#ifdef _DEBUG 
#pragma comment(lib,"sfml-graphics-d.lib") 
#pragma comment(lib,"sfml-audio-d.lib") 
#pragma comment(lib,"sfml-system-d.lib") 
#pragma comment(lib,"sfml-window-d.lib") 
#pragma comment(lib,"sfml-network-d.lib") 
#else 
#pragma comment(lib,"sfml-graphics.lib") 
#pragma comment(lib,"sfml-audio.lib") 
#pragma comment(lib,"sfml-system.lib") 
#pragma comment(lib,"sfml-window.lib") 
#pragma comment(lib,"sfml-network.lib") 
#endif 

#include "Game.h"
#include <random>
#include <time.h>

/// <summary>
/// main enrtry point
/// </summary>
/// <returns>success or failure</returns>
int main()
{
	srand(time(nullptr));
	Game game;
	game.run();

	return 1; // success
}