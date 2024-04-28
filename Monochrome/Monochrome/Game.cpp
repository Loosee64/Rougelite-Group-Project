/// <summary> 
/// @author Cialan Patterson (C00297034)
/// @author Stephen Arthur (C00295678)
/// @author Kacie Franklin (C00299407)
/// @author RoBert McGregor (C00302210)
/// @date April 2024
/// </summary>

#include "Game.h"
#include <iostream>
#include <cstdlib>  // include support for randomizing
#include <ctime>   // supports ctime function

// GameState Game::s_gameStateCur = GameState::SplashScreen;

/// <summary>
/// default constructor
/// setup the window properties
/// load and setup the text 
/// load and setup the image
/// </summary>
Game::Game() :
	m_window{ sf::VideoMode{ SCREEN_WIDTH, SCREEN_HEIGHT, 32U }, "SFML Game" },
	m_exitGame{false} //when true game will exit
{
	//m_camera.setSize(SCREEN_WIDTH, SCREEN_HEIGHT);
	//m_defaultCentre = m_window.getView().getCenter();

	//setupFontAndText(); // load font 
	//setupSprite(); // load texture
	//setupRoomArray();
	//loading = false;
	
	// setGameState(GameState::SplashScreen);
}

/// <summary>
/// default destructor we didn't dynamically allocate anything
/// so we don't need to free it, but mthod needs to be here
/// </summary>
Game::~Game(){}

#ifdef CAMERA_HPP
/// <summary>
/// unused, returns the current view
/// </summary>
/// <returns> camera used for m_window</returns>
sf::View Game::getCamera()
{
	return m_camera;
}
#endif

/// <summary>
/// handle user and system events/ input
/// get key presses/ mouse moves etc. from OS
/// and user :: Don't do game update here
/// </summary>
void Game::processEvents()
{
	sf::Event newEvent;
	while (m_window.pollEvent(newEvent))
	{
		if ( sf::Event::Closed == newEvent.type) // window message
		{
			m_exitGame = true;
		}
		if (sf::Event::KeyPressed == newEvent.type) //user pressed a key
		{
			processKeys(newEvent);
			// processEventsStates(newEvent);
		}
	}
}

/// <summary>
/// sets up the texture and sets the starting location for all doors
/// doors 0, 1 - top wall, doors 2, 3 - bottom wall, doors 4, 5 - left wall, doors 6, 7 - right wall
/// </summary>
void Game::setupDoors()
{
	m_doorsTexture.loadFromFile("ASSETS\\IMAGES\\rooms\\closed_wall.png");

	for (int i = 0; i < 8; i++) {
		m_doors[i].setTexture(m_doorsTexture);
		m_doors[i].setScale(2.f, 2.f);
	}
	m_doors[2].setRotation(180.f);
	m_doors[3].setRotation(180.f);
	m_doors[4].setRotation(270.f);
	m_doors[5].setRotation(270.f);
	m_doors[6].setRotation(90.f);
	m_doors[7].setRotation(90.f);
	
	sf::Vector2f doorBounds = {m_doors[0].getGlobalBounds().width, m_doors[0].getGlobalBounds().width}; // max size for doors
	sf::Vector2f firstDoorPos = { SCREEN_WIDTH - doorBounds.x, SCREEN_HEIGHT + doorBounds.y }; // position of first door on wall (even index)
	firstDoorPos /= 2.f;
	m_doors[0].setPosition(firstDoorPos.x, 0.f);
	m_doors[1].setPosition(firstDoorPos.x + SCREEN_WIDTH, 0.f);
	// m_doors[2].setOrigin(0.f, m_doors[2].getLocalBounds().height);
	// m_doors[3].setOrigin(0.f, m_doors[3].getLocalBounds().width);
	m_doors[4].setPosition(0.f, firstDoorPos.y);
	m_doors[5].setPosition(0.f, firstDoorPos.y + SCREEN_HEIGHT);
	// m_doors[6].setOrigin(m_doors[6].getLocalBounds().width, 0.f);
	// m_doors[7].setOrigin(m_doors[7].getLocalBounds().width, 0.f);
	moveDoors(); // setup doors 2, 3, 6, and 7
}

//void Game::renderWalls()
//{
//
//}

/// <summary>
/// deal with key presses from the user
/// </summary>
/// <param name="t_event">key press event</param>
void Game::processKeys(sf::Event t_event)
{
	//if (sf::Keyboard::Escape == t_event.key.code)
	//{
	//	m_exitGame = true;
	//}
}

/// <summary>
/// Update the game world
/// called by main
/// </summary>
/// <param name="t_deltaTime"> time interval per frame </param>
void Game::update(sf::Time t_deltaTime)
{
	//if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) //Temp input for debugging
	//{
	//	upStation.reset();
	//}


	if (m_exitGame)
	{
		m_window.close();
	}

	// updateStates(t_deltaTime);

	moveRoom();
	detective.update();
	playerMovement();
	updatePlayerBullet();

	//updateCamera(detective.getPosition()); RoB commented out
	//if (bullet.getFrames() == 1)
	//{
	//	//detective.shootingDamage(bullet.getWeapon()); //(disabled to make testing easier)
	//}
	checkCollisions();
	if (m_boomFinish == 1) {
		m_boomFinish = boomEffect(m_boomPos, bullet.getBoom(), 1, 100);
	}
	updateEnemies();

	mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(m_window)) + m_offset;
	//std::cout << mousePos.x << std::endl;
	
}


 
/// <summary>
/// draw the frame and then switch buffers
/// called from main
/// </summary>
void Game::render()
{
	m_window.clear(sf::Color::White);
	// renderWalls();
	//m_window.draw(m_welcomeMessage);
	//m_window.draw(m_logoSprite);
	// m_window.clear(m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getRoom()); // temp clear the screen to the color of the room generated
	int source = roomPos.y * MAX_COL + roomPos.x;
	if (m_roomsArray[source].getSourceRoom() != -1) {
		source = m_roomsArray[source].getSourceRoom();
	}
	m_window.draw(m_roomsArray[source].getSprite());
	renderDoors();
	updateCamera(detective.getPosition());
	renderEnemies();
	m_window.draw(bullet.getBoom());
	// m_window.draw(upStation.getBody());
	m_window.draw(detective.getSprite());
	m_window.draw(bullet.getSprite());
	
	m_window.draw(bullet.getFlames());
}

/// <summary>
/// load all the game content
/// called from main
/// </summary>
/// <param name="t_loading"> sprite for loading screen (splash screen) </param>
void Game::setupGame(sf::RectangleShape t_loading)
{
	m_camera.setSize(SCREEN_WIDTH, SCREEN_HEIGHT);
	m_defaultCentre = m_window.getView().getCenter();

	m_window.draw(t_loading);
	m_window.display();
	setupFontAndText(); // load font 
	setupSprite(); // load texture
	setupRoomArray();
	setupDoors();
}

/// <summary>
/// returns reference to game window
/// used by main to draw state screens after loading is complete
/// </summary>
/// <returns> reference to m_window </returns>
sf::RenderWindow& Game::getGameWindow()
{
	return m_window;
}

/// <summary>
/// load the font and setup the text message for screen
/// </summary>
void Game::setupFontAndText()
{
	if (!m_ArialBlackfont.loadFromFile("ASSETS\\FONTS\\ariblk.ttf"))
	{
		std::cout << "problem loading arial black font" << std::endl;
	}
	if (!m_fontAmaticSCRegular.loadFromFile("ASSETS\\FONTS\\amatic\\AmaticSC-Regular.ttf"))
	{
		std::cout << "AmaticSC-Regular.ttf load failed.";
	}
	if (!m_fontMoinho_1.loadFromFile("ASSETS\\FONTS\\\moinho\\moinho_1.otf"))
	{
		std::cout << "moinho_1.otf load failed.";
	}
	m_welcomeMessage.setFont(m_ArialBlackfont);
	m_welcomeMessage.setString("SFML Game");
	m_welcomeMessage.setStyle(sf::Text::Underlined | sf::Text::Italic | sf::Text::Bold);
	m_welcomeMessage.setPosition(40.0f, 40.0f);
	m_welcomeMessage.setCharacterSize(80U);
	m_welcomeMessage.setOutlineColor(sf::Color::Red);
	m_welcomeMessage.setFillColor(sf::Color::Black);
	m_welcomeMessage.setOutlineThickness(3.0f);

}

/// <summary>
/// load the texture and setup the sprite for the logo
/// </summary>
void Game::setupSprite()
{
	if (!m_logoTexture.loadFromFile("ASSETS\\IMAGES\\SFML-LOGO.png"))
	{
		// simple error message if previous call fails
		std::cout << "problem loading logo" << std::endl;
	}
	m_logoSprite.setTexture(m_logoTexture);
	m_logoSprite.setPosition(300.0f, 180.0f);

	//sf::Texture nullTexture;
	//for (int i = 0; i < 6; i++) {
	//	m_doors[i].setTexture(nullTexture);
	//	m_doors[i].setTextureRect(sf::IntRect(0, 0, 32, 32));
	//	m_doors[i].setOrigin(16.f, 16.f);
	//}
	//m_doors[0].setPosition(SCREEN_WIDTH / 2.f, 20.f);
	//m_doors[1].setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 20.f);
	//m_doors[2].setPosition(20.f, SCREEN_HEIGHT / 2.f);
	//m_doors[3].setPosition(SCREEN_WIDTH - 20.f, SCREEN_HEIGHT / 2.f);
}

/// <summary>
/// setup the room array
/// process door locations in each room
/// </summary>
void Game::setupRoomArray()
{
	int roomY = rand() % (MAX_ROW - 2) + 1;
	int roomX = rand() % (MAX_COL - 2) + 1;
	int roomIndex = roomY * MAX_COL + roomX; // randomly place the detective starting room
	for (int i = 0; i < MAX_ROW * MAX_COL; i++) {
		m_roomsArray[i].setupRoom();
		// check if room is empty (placeholder for minimap)
		//if (m_roomsArray[i].getRoom() != RoomType::Null) {
		//	std::cout << " (" << std::to_string(i % MAX_COL) << ", " << std::to_string(i / MAX_COL) << ")"; // display vector position of empty room
		//}
		if (abs(i - roomIndex) == 1 || abs(i - roomIndex) == MAX_COL) {
			m_roomsArray[i].generateNew(false);
		}
		if (i % MAX_COL != 0) {
			if (m_roomsArray[i - 1].checkWide()) {
				m_roomsArray[i].setConjoined(i - 1);
				continue;
			}
		}
		if (i / MAX_COL != 0) {
			if (m_roomsArray[i - MAX_COL].checkTall()) {
				m_roomsArray[i].setConjoined(i - MAX_COL);
				continue;
			}
		}
		if (i % MAX_COL != 0 && i / MAX_COL != 0) {
			if (m_roomsArray[i - MAX_COL - 1].checkWide() && m_roomsArray[i - MAX_COL - 1].checkTall()) {
				continue;
			}
		}
		if ((m_roomsArray[i].checkWide() && i + 1 == roomIndex) || 
			(m_roomsArray[i].checkTall() && (i + MAX_COL == roomIndex || i + MAX_COL + 1 == roomIndex))) {
			m_roomsArray[i].generateNew(RoomType::Hall);
		}
		if (m_roomsArray[i].checkWide()) {
			if (i % MAX_COL == MAX_COL - 1) {
				m_roomsArray[i].deleteRoom();
			}
		}
		if (m_roomsArray[i].checkTall()) {
			if (i / MAX_COL == MAX_ROW - 1) {
				m_roomsArray[i].deleteRoom();
			}
		}
	}
	m_roomsArray[roomIndex].generateNew(RoomType::Detective); // overwrite room with detective room
	roomPos = { roomIndex % MAX_COL, roomIndex / MAX_COL };

	bool top = false, bottom = false, left = false, right = false; // true if room is against respective wall
	for (int i = 0; i < MAX_ROW * MAX_COL; i++) {
		if (m_roomsArray[i].isEmpty() || m_roomsArray[i].getSourceRoom() != -1) {
			continue;
		}
		top = false;
		bottom = false;
		left = false;
		right = false;
		if (i / MAX_COL == 0) top = true;
		if (i / MAX_COL == MAX_ROW - 1) bottom = true;
		if (i % MAX_COL == 0) left = true;
		if (i % MAX_COL == MAX_COL - 1) right = true;


		if (m_roomsArray[i].checkWide()) {
			if (i / MAX_COL == MAX_ROW - 2) bottom = true;
			if (!top) {
				if (!m_roomsArray[i - MAX_COL].isEmpty()) {
					m_roomsArray[i].setDoorTrue(0);
				}
				if (!m_roomsArray[i - MAX_COL + 1].isEmpty()) {
					m_roomsArray[i].setDoorTrue(1);
				}
			}
			if (!bottom) {
				if (!m_roomsArray[i + MAX_COL].isEmpty()) {
					m_roomsArray[i].setDoorTrue(2);
				}
				if (!m_roomsArray[i + MAX_COL + 1].isEmpty()) {
					m_roomsArray[i].setDoorTrue(3);
				}
			}
		}
		else {
			if (!top) {
				if (!m_roomsArray[i - MAX_COL].isEmpty()) {
					m_roomsArray[i].setDoorTrue(0);
				}
			}
			if (!bottom) {
				if (!m_roomsArray[i + MAX_COL].isEmpty()) {
					m_roomsArray[i].setDoorTrue(2);
				}
			}
			if (m_roomsArray[i].checkTall()) {
				if (i % MAX_COL == MAX_COL - 2) right = true;
				if (!left) {
					if (!m_roomsArray[i - 1].isEmpty()) {
						m_roomsArray[i].setDoorTrue(4);
					}
					if (!m_roomsArray[i + MAX_COL - 1].isEmpty()) {
						m_roomsArray[i].setDoorTrue(5);
					}
				}
				if (!right) {
					if (!m_roomsArray[i + 2].isEmpty()) {
						m_roomsArray[i].setDoorTrue(6);
					}
					if (!m_roomsArray[i + MAX_COL + 2].isEmpty()) {
						m_roomsArray[i].setDoorTrue(7);
					}
				}
			}
			else {
				if (!left) {
					if (!m_roomsArray[i - 1].isEmpty()) {
						m_roomsArray[i].setDoorTrue(4);
					}
				}
				if (!right) {
					if (!m_roomsArray[i + 1].isEmpty()) {
						m_roomsArray[i].setDoorTrue(6);
					}
				}
			}
		}
		if (m_roomsArray[i].getDoorPositions() == 1) {
			m_roomsArray[i].deleteRoom();
		}
	}
}

/// <summary>
/// moves the player between rooms
/// </summary>
void Game::moveRoom()
{
	canMoveRoom--; // decrement each frame
	bool roomEmpty = false; // true if room player is attempting to move to isn't empty
	sf::Vector2i attemptRoom = roomPos; // room player is trying to move to
	sf::Vector2i lastRoom = roomPos; //last room the player was in
	const int curRoomIndex = { roomPos.y * MAX_COL + roomPos.x }; // index of current room
	const sf::Vector2f roomBounds{ m_roomsArray[curRoomIndex].getSize() }; // size of current room
	const sf::FloatRect playerBounds = detective.getHitBox(); // global bounds of player sprite


	// check if room is wide or tall
	if (playerBounds.left > SCREEN_WIDTH) {
		attemptRoom.x++; // in right half of wide room
	}
	if (playerBounds.top > SCREEN_HEIGHT) {
		attemptRoom.y++; // in bottom half of wide room
	}
	if (playerBounds.top < 10) {
		attemptRoom.y--; // room above current
	}
	else if (playerBounds.top + playerBounds.height > roomBounds.y - 10) {
		attemptRoom.y++; // room below current
	}
	else if (playerBounds.left < 10) {
		attemptRoom.x--; // room to left of current
	}
	else if (playerBounds.left + playerBounds.width > roomBounds.x - 10) {
		attemptRoom.x++; // room to right of current
	}
	else {
		attemptRoom = roomPos; // reset to top left if not entered door
	}
	int attemptIndex = attemptRoom.y * MAX_COL + attemptRoom.x; // index of desired room
	roomEmpty = m_roomsArray[attemptIndex].getRoom() == RoomType::Null; // check if room isn't empty
	// check if room is attached to another room
	if (m_roomsArray[attemptIndex].getSourceRoom() != -1) {
		attemptIndex = m_roomsArray[attemptIndex].getSourceRoom();
		attemptRoom = { attemptIndex % MAX_COL, attemptIndex / MAX_ROW };
		roomEmpty = false;
	}

	if (attemptIndex == curRoomIndex) {
		roomEmpty = true;
	}
	// check if player can move into the room
	if (canMoveRoom <= 0 && !roomEmpty) {
		roomPos = attemptRoom; // set vector position to desired position
		moveDoors();
		screenWrap(roomPos, lastRoom);
		spawnEnemies();
		canMoveRoom = 20; // 20 frames	
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::E)) {
		std::cout << roomPos.x << ", " << roomPos.y << std::endl; // check current vector position in room array
	}

	//if (m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getRoom() == sf::Color::Blue)
	//{
	//	upStation.spawn();
	//}
	//else
	//{
	//	upStation.despawn();
	//}
}

/// <summary>
/// checks the size of the current room, and places doors on right wall and bottom wall appropriately
/// called from setupDoors and moveRoom
/// </summary>
void Game::moveDoors()
{
	const sf::Vector2f curRoomSize = m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getSize(); // size of current room
	const sf::Vector2f doorBounds = { m_doors[0].getGlobalBounds().width, m_doors[0].getGlobalBounds().width }; // max height and width of doors
	sf::Vector2f firstDoorPos = { SCREEN_WIDTH + doorBounds.x, SCREEN_HEIGHT - doorBounds.y}; // position of first door on wall (read left to right, top to bottom)
	firstDoorPos /= 2.f;

	m_doors[2].setPosition(firstDoorPos.x, curRoomSize.y);
	m_doors[3].setPosition(firstDoorPos.x + SCREEN_WIDTH, curRoomSize.y);
	m_doors[6].setPosition(curRoomSize.x, firstDoorPos.y);
	m_doors[7].setPosition(curRoomSize.x, firstDoorPos.y + SCREEN_HEIGHT);
}

/// <summary>
/// checks if player is colliding with enemies
/// checks if enemies are colliding with bullets
/// calls functions related to boom
/// pushes player out of static room objects
/// </summary>
void Game::checkCollisions()
{
	const int roomIndex = roomPos.y * MAX_COL + roomPos.x;
	const sf::FloatRect playerHitBox = detective.getHitBox();
	const sf::FloatRect bulletHurtBox = bullet.getHitBox();
	const int blinkersInRoom = m_roomsArray[roomIndex].getNumEnemy(0);
	const int crawlersInRoom = m_roomsArray[roomIndex].getNumEnemy(1);
	const int eyerisInRoom = m_roomsArray[roomIndex].getNumEnemy(2);
	for (int i = 0; i < blinkersInRoom; i++) {
		if (blinkers[i].getHitBox().intersects(playerHitBox)) {
			detective.damage();
		}
		if (blinkers[i].checkBounds(bulletHurtBox)) {
			if (bullet.getWeapon() != Weapon::Revolver2 && bullet.getWeapon() != Weapon::Pipe && bullet.getWeapon() != Weapon::Pipe2)
			{
				bullet.setInactive();
				bullet.renderBoom(true);
			}
			if (bullet.getWeapon() == Weapon::Shotgun2)
			{
				m_boomFinish = 1;
				m_boomPos = bullet.getPosition();
			}
		}
	}
	for (int i = 0; i < crawlersInRoom; i++) {
		if (crawlers[i].getHitBox().intersects(playerHitBox)) {
			detective.damage();
		}
		if (crawlers[i].checkBounds(bulletHurtBox)) {
			if (bullet.getWeapon() != Weapon::Revolver2 && bullet.getWeapon() != Weapon::Pipe && bullet.getWeapon() != Weapon::Pipe2)
			{
				bullet.setInactive();
				bullet.renderBoom(true);
			}
			if (bullet.getWeapon() == Weapon::Shotgun2)
			{
				m_boomFinish = 1;
				m_boomPos = bullet.getPosition();
			}
		}
	}
	for (int i = 0; i < eyerisInRoom; i++) {
		if (eyes[i].getHitBox().intersects(playerHitBox)) {
			detective.damage();
		}
		if (eyes[i].checkBounds(bulletHurtBox)) {
			if (bullet.getWeapon() != Weapon::Revolver2 && bullet.getWeapon() != Weapon::Pipe && bullet.getWeapon() != Weapon::Pipe2)
			{
				bullet.setInactive();
				bullet.renderBoom(true);
			}
			if (bullet.getWeapon() == Weapon::Shotgun2)
			{
				m_boomFinish = 1;
				m_boomPos = bullet.getPosition();
			}
		}
	}

	sf::Vector2f playerSafePos = detective.getPosition(); // position of player before colliding with objects
	const int objInRoom = m_roomsArray[roomIndex].getNumObj(); // number of objects in current room
	if (objInRoom == 0)
	{
		return;
	}
	// checks if player is colliding with any objects
	for (int i = 0; i < objInRoom; i++) {
		if (detective.getHitBox().intersects(m_roomsArray[roomIndex].getRoomObj(i)))
		{
			detective.setPosition(playerSafePos);
			//bullet.setWeaponsArray(upStation.getType());
			//if (upStation.getType() == 3)
			//{
			//	detective.upgradeHealth();
			//}
			//upStation.setInactive();
		}
	}
}

/// <summary>
/// moves player on window
/// </summary>
void Game::playerMovement()
{
	sf::Vector2f moveAmount{ 0.f, 0.f }; // amount player is moving
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		moveAmount += detective.move(Direction::North); // move up
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		moveAmount += detective.move(Direction::South); // move down
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		moveAmount += detective.move(Direction::West); // move left
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		moveAmount += detective.move(Direction::East); // move right
	}
	moveAmount = normaliseMove(moveAmount, float(detective.getSpeed())); // normalises movement
	const sf::Vector2f desiredPos(moveAmount + detective.getPosition()); // position player would land after move
	const sf::Vector2f playerSize = { detective.getHitBox().width / 2.f, detective.getHitBox().height / 2.f }; // distance from player origin
	// if player would move into left or right wall
	if (!borderCheck(sf::Vector2f{ desiredPos.x, detective.getPosition().y }, playerSize)) {
		moveAmount.x = 0.f; // set horizontal move to zero
	}
	// if player would move into top or bottom wall
	if (!borderCheck(sf::Vector2f{detective.getPosition().x, desiredPos.y}, playerSize)) {
		moveAmount.y = 0.f; // set vertical move to zero
	}
	detective.moveBy(moveAmount);
}

void Game::updatePlayerBullet()
{
	bullet.update();
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && bullet.readyToFire())
	{
		if (detective.getHealth() > bullet.getMinHealth())
		{
			bullet.prepareFire(mousePos, detective.getPosition());
		}
		bullet.setFramesZero();
	}
	if (bullet.activeCheck())
	{
		bullet.fire(mousePos, detective.getPosition());
		if (!borderCheck(bullet.getPosition(), sf::Vector2f{ bullet.getHitBox().width / 2.f, bullet.getHitBox().height / 2.f }))
		{
			bullet.reset();
		}
	}
	//if (detective.getHealth() == 1)
	//{
	//	std::cout << "Low health";
	//}
	else
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
		{
			bullet.swapWeapon(0);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
		{
			bullet.swapWeapon(1);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
		{
			bullet.swapWeapon(2);
		}
		bullet.setPosition(sf::Vector2f{ 10000.f, 10000.f });
	}
}

/// <summary>
/// normalises movement to speed
/// </summary>
/// <param name="t_vector"> vector of movement </param>
/// <param name="t_speed"> speed entity is moving </param>
/// <returns> normalised vector </returns>
sf::Vector2f Game::normaliseMove(sf::Vector2f t_vector, float t_speed)
{
	float normalise = 0.f; // inverse of hypenthenuse of angle
	normalise = t_speed / sqrtf((t_vector.x * t_vector.x) + (t_vector.y * t_vector.y));
	// stops div0 errors
	if (normalise < t_speed) {
		t_vector = t_vector * normalise; // multiply vector by normal
	}
	return t_vector;
}

/// <summary>
/// checks if entity would enter a door or collide with a wall
/// </summary>
/// <param name="t_pos"> position of potential collision </param>
/// <param name="t_distFromO"> global distance of position from entity edge </param>
/// <returns> true if no collision would occurred, false otherwise </returns>
bool Game::borderCheck(sf::Vector2f t_pos, sf::Vector2f t_distFromO)
{
	if (checkDoors(t_pos, t_distFromO)) { return true; } // check if entity would enter door
	const sf::Vector2f distFromEdge{ t_distFromO.x + float(WALL_BUFFER), t_distFromO.y + float(WALL_BUFFER)}; // distance of entity origin from wall
	const sf::Vector2f roomEdge{ m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getSize() }; // edge of current room

	// if player would enter right wall
	if (t_pos.x > roomEdge.x - distFromEdge.x)
	{
		return false;
	}
	// left wall
	if (t_pos.x <= distFromEdge.x)
	{
		return false;
	}
	// bottom wall
	if (t_pos.y > roomEdge.y - distFromEdge.y)
	{
		return false;
	}
	// top wall
	if (t_pos.y <= distFromEdge.y)
	{
		return false;
	}
	return true; // return true if no collisions occurred
}

/// <summary>
/// checks if entity would move into an empty door
/// called for player boundary checking
/// </summary>
/// <param name="t_pos"> position of potential entry </param>
/// <param name="t_distFromO"> global distance for entity origin </param>
/// <returns> true if entity entered empty door </returns>
bool Game::checkDoors(sf::Vector2f t_pos, sf::Vector2f t_distFromO)
{
	const int doorPos = m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getDoorPositions(); // prime representation of doors in room
	sf::FloatRect doorBounds; // boundary of door
	sf::Vector2f spriteEdge; // edge of sprite

	spriteEdge = { t_pos.x, t_pos.y - t_distFromO.y }; // top of sprite
	// top > left
	if (doorPos % 2 == 0)
	{
		doorBounds = m_doors[0].getGlobalBounds();
		if (doorBounds.contains(spriteEdge)) return true;
	}
	// top > right
	if (doorPos % 3 == 0)
	{
		doorBounds = m_doors[1].getGlobalBounds();
		if (doorBounds.contains(spriteEdge)) return true;
	}
	spriteEdge = { t_pos.x, t_pos.y + t_distFromO.y }; // bottom of sprite
	// bottom > left
	if (doorPos % 5 == 0)
	{
		doorBounds = m_doors[2].getGlobalBounds();
		if (doorBounds.contains(spriteEdge)) return true;
	}
	// bottom > right
	if (doorPos % 7 == 0)
	{
		doorBounds = m_doors[3].getGlobalBounds();
		if (doorBounds.contains(spriteEdge)) return true;
	}
	spriteEdge = { t_pos.x - t_distFromO.x, t_pos.y }; // left of sprite
	// left > top
	if (doorPos % 11 == 0)
	{
		doorBounds = m_doors[4].getGlobalBounds();
		if (doorBounds.contains(spriteEdge)) return true;
	}
	// left > bottom
	if (doorPos % 13 == 0)
	{
		doorBounds = m_doors[5].getGlobalBounds();
		if (doorBounds.contains(spriteEdge)) return true;
	}
	spriteEdge = { t_pos.x + t_distFromO.x, t_pos.y }; // right of sprite
	// right > top
	if (doorPos % 17 == 0)
	{
		doorBounds = m_doors[6].getGlobalBounds();
		if (doorBounds.contains(spriteEdge)) return true;
	}
	// right > bottom
	if (doorPos % 19 == 0)
	{
		doorBounds = m_doors[7].getGlobalBounds();
		if (doorBounds.contains(spriteEdge)) return true;
	}
	return false; // if entity hasn't entered a door or door isn't empty
}

/// <summary>
/// renders and updates the effect of explosion when hitting empty with upgraded shotgun
/// </summary>
/// <param name="t_target"> position of effect origin </param>
/// <param name="t_body"> boom effect (yellow circle) </param>
/// <param name="t_min"> minimum size of effect </param>
/// <param name="t_max"> maximum size of effect </param>
/// <returns> 0 if boom is at max size, 1 otherwise </returns>
int Game::boomEffect(sf::Vector2f t_target, sf::CircleShape t_body, float t_min, float t_max)
{
	float radius = t_body.getRadius(); // radius of boom
	t_body.setOrigin(radius / 2.f, radius / 2.f); // set origin

	t_body.setPosition(t_target); 
	if (radius < t_max && !m_maxBoomReached)
	{
		radius += 5; // increase radius
	}
	if (radius >= t_max)
	{
		m_maxBoomReached = true;
	}
	if (radius > t_min && m_maxBoomReached)
	{
		radius -= 2; // reduce radius
	}
	t_body.setRadius(radius);
	bullet.setBoom(t_body);
	if (radius < t_min)
	{
		m_maxBoomReached = false;
		return 0;
	}
	else
	{
		return 1;
	}
}

void Game::screenWrap(sf::Vector2i t_nowRoom, sf::Vector2i t_lastRoom)
{
	sf::Vector2f wrapPos; //Position the Player is set to when they wrap around the screen
	int index = t_nowRoom.x * t_nowRoom.y;
	if (t_nowRoom.x < t_lastRoom.x)//room to the left
	{
		wrapPos = { SCREEN_WIDTH - 50, SCREEN_HEIGHT / 2 };
	}
	if (t_nowRoom.x > t_lastRoom.x)//room to the right
	{
		wrapPos = { 50, SCREEN_HEIGHT / 2 };
	}
	
	if (t_nowRoom.y < t_lastRoom.y)//room above
	{
		wrapPos = { SCREEN_WIDTH / 2, SCREEN_HEIGHT - 50 };
	}
	if (t_nowRoom.y > t_lastRoom.y)//room below
	{
		wrapPos = { SCREEN_WIDTH / 2, 50 };
	}

	//if (m_roomsArray[index].getSourceRoom() == index - 1)
	//{
	//	wrapPos.x *= 1.5;
	//}
		// wrap screen at SCREEN_WIDTH x 1.5
	

	detective.setPosition(wrapPos);
}

/// <summary>
/// <summary>
/// checks door locations in current room and draws them to the screen if present
/// </summary>
void Game::renderDoors()
{
	const int doorPlace = m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getDoorPositions();
	if (doorPlace % 2 != 0) { m_window.draw(m_doors[0]); }
	if (doorPlace % 3 != 0) { m_window.draw(m_doors[1]); }
	if (doorPlace % 5 != 0) { m_window.draw(m_doors[2]); }
	if (doorPlace % 7 != 0) { m_window.draw(m_doors[3]); }
	if (doorPlace % 11 != 0) { m_window.draw(m_doors[4]); }
	if (doorPlace % 13 != 0) { m_window.draw(m_doors[5]); }
	if (doorPlace % 17 != 0) { m_window.draw(m_doors[6]); }
	if (doorPlace % 19 != 0) { m_window.draw(m_doors[7]); }
}

/// <summary>
/// checks the boundaries of the view and sets its centre to the players
/// </summary>
/// <param name="t_playerPos"></param>
void Game::updateCamera(sf::Vector2f t_playerPos)
{
	sf::Vector2f camCenter = t_playerPos; // set the camera position
	const sf::Vector2f currentRoomSize = m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getSize(); // size of current room
	// const sf::Vector2f camMidPoint = m_camera.getSize() / 2.f; // OLD, distance from camera to edge of camera 
	// std::cout << camCenter.y + camMidPoint.y << std::endl; // temp

	if (camCenter.x < SCREEN_WIDTH / 2.f)
	{
		camCenter.x = SCREEN_WIDTH / 2.f;
	}
	else if (camCenter.x > currentRoomSize.x - SCREEN_WIDTH / 2.f)
	{
		camCenter.x = currentRoomSize.x - SCREEN_WIDTH / 2.f;
	}
	if (camCenter.y < SCREEN_HEIGHT / 2.f)
	{
		camCenter.y = SCREEN_HEIGHT / 2.f;
	}
	else if (camCenter.y > currentRoomSize.y - SCREEN_HEIGHT / 2.f)
	{
		camCenter.y = currentRoomSize.y - SCREEN_HEIGHT / 2.f;
	}

	m_camera.setCenter(camCenter); // set view center
	m_offset = camCenter - m_defaultCentre; // set offset for bullet
	//std::cout << m_camera.getCenter().x << std::endl;

	m_window.setView(m_camera);
}

void Game::updateEnemies()
{
	const int roomIndex = roomPos.y * MAX_COL + roomPos.x;
	const sf::Vector2f playerPos = detective.getPosition();
	const int blinkersInRoom = m_roomsArray[roomIndex].getNumEnemy(0);
	const int crawlersInRoom = m_roomsArray[roomIndex].getNumEnemy(1);
	const int eyerisInRoom = m_roomsArray[roomIndex].getNumEnemy(2);
	for (int i = 0; i < blinkersInRoom; i++){
		blinkers[i].setPlayerPos(playerPos);
		blinkers[i].update();
	}
	for (int i = 0; i < crawlersInRoom; i++) {
		crawlers[i].setPlayerPos(playerPos);
		crawlers[i].update();
	}
	for (int i = 0; i < eyerisInRoom; i++) {
		eyes[i].setPlayerPos(playerPos);
		eyes[i].update();
	}
}

void Game::renderEnemies()
{
	const int roomIndex = roomPos.y * MAX_COL + roomPos.x;
	const int blinkersInRoom = m_roomsArray[roomIndex].getNumEnemy(0);
	const int crawlersInRoom = m_roomsArray[roomIndex].getNumEnemy(1);
	const int eyerisInRoom = m_roomsArray[roomIndex].getNumEnemy(2);
	for (int i = 0; i < blinkersInRoom; i++){
		m_window.draw(blinkers[i].getBullet());
		m_window.draw(blinkers[i].getBody());
	}
	for (int i = 0; i < crawlersInRoom; i++) {
		m_window.draw(crawlers[i].getBody());
	}
	for (int i = 0; i < eyerisInRoom; i++) {
		m_window.draw(eyes[i].getBullet());
		m_window.draw(eyes[i].getBody());
	}
}

void Game::spawnEnemies()
{
	const int roomIndex = roomPos.y * MAX_COL + roomPos.x;
	const int blinkersInRoom = m_roomsArray[roomIndex].getNumEnemy(0);
	const int crawlersInRoom = m_roomsArray[roomIndex].getNumEnemy(1);
	const int eyerisInRoom = m_roomsArray[roomIndex].getNumEnemy(2);
	for (int i = 0; i < blinkersInRoom; i++) {
		blinkers[i].respawn();
	}
	for (int i = 0; i < crawlersInRoom; i++) {
		crawlers[i].respawn();
	}
	for (int i = 0; i < eyerisInRoom; i++) {
		eyes[i].respawn();
	}
}

#ifdef STATES_HPP
/// <summary>
/// Sets private state var, may trigger transitions later.
/// </summary>
/// <param name="t_gameStateNew">Newly triggered game state</param>
void Game::setGameState(GameState t_gameStateNew)
{
	s_gameStateCur = t_gameStateNew;
}
/// <summary>
/// Gets current state var, might be used for state entry/exit code
/// </summary>
/// <returns>Current state as enum</returns>
GameState Game::getGameState()
{
	return s_gameStateCur;
}

/// <summary>
/// Switch for state classes, 1/3. Powers interactions per state.
/// </summary>
/// <param name="t_deltaTime">Deltatime copied to state</param>
void Game::updateStates(sf::Time t_deltaTime)
{
	switch (s_gameStateCur)
	{
	case GameState::SplashScreen:
		m_stSplashScreen.OnUpdate(t_deltaTime);
		break;
	case GameState::MainMenu:
		m_stMainMenu.OnUpdate(t_deltaTime);
		break;
	case GameState::Gameplay:
		m_stGameplay.OnUpdate(t_deltaTime);
		break;
	case GameState::GameplayPause:
		m_stGameplayPause.OnUpdate(t_deltaTime);
		break;
	case GameState::InvWeapons:
		m_stInvWeapons.OnUpdate(t_deltaTime);
		break;
	case GameState::InvMedals:
		m_stInvMedals.OnUpdate(t_deltaTime);
		break;
	case GameState::InvMap:
		m_stInvMap.OnUpdate(t_deltaTime);
		break;
	case GameState::MedalDisplay:
		m_stMedalDisplay.OnUpdate(t_deltaTime);
		break;
	case GameState::WinScreen:
		m_stWinScreen.OnUpdate(t_deltaTime);
		break;
	case GameState::LoseScreen:
		m_stLoseScreen.OnUpdate(t_deltaTime);
		break;
	default:
		break;
	}
}
/// <summary>
/// Switch for state classes, 2/3. Handles rendering objects per state.
/// </summary>
/// <param name="t_window">Target window referenced to state</param>
void Game::renderStates(sf::RenderWindow& t_window)
{
	switch (s_gameStateCur)
	{
	case GameState::SplashScreen:
		m_stSplashScreen.OnRender(m_window);
		break;
	case GameState::MainMenu:
		m_stMainMenu.OnRender(m_window);
		break;
	case GameState::Gameplay:
		m_stGameplay.OnRender(m_window);
		break;
	case GameState::GameplayPause:
		m_stGameplayPause.OnRender(m_window);
		break;
	case GameState::InvWeapons:
		m_stInvWeapons.OnRender(m_window);
		break;
	case GameState::InvMedals:
		m_stInvMedals.OnRender(m_window);
		break;
	case GameState::InvMap:
		m_stInvMap.OnRender(m_window);
		break;
	case GameState::MedalDisplay:
		m_stMedalDisplay.OnRender(m_window);
		break;
	case GameState::WinScreen:
		m_stWinScreen.OnRender(m_window);
		break;
	case GameState::LoseScreen:
		m_stLoseScreen.OnRender(m_window);
		break;
	default:
		break;
	}
}
/// <summary>
/// Switch for state classes, 2/3. Handles input per state.
/// </summary>
/// <param name="t_event">Current event copied to state</param>
void Game::processEventsStates(sf::Event t_event)
{
	switch (s_gameStateCur)
	{
	case GameState::SplashScreen:
		m_stSplashScreen.OnProcessEvents(t_event);
		break;
	case GameState::MainMenu:
		m_stMainMenu.OnProcessEvents(t_event);
		break;
	case GameState::Gameplay:
		m_stGameplay.OnProcessEvents(t_event);
		break;
	case GameState::GameplayPause:
		m_stGameplayPause.OnProcessEvents(t_event);
		break;
	case GameState::InvWeapons:
		m_stInvWeapons.OnProcessEvents(t_event);
		break;
	case GameState::InvMedals:
		m_stInvMedals.OnProcessEvents(t_event);
		break;
	case GameState::InvMap:
		m_stInvMap.OnProcessEvents(t_event);
		break;
	case GameState::MedalDisplay:
		m_stMedalDisplay.OnProcessEvents(t_event);
		break;
	case GameState::WinScreen:
		m_stWinScreen.OnProcessEvents(t_event);
		break;
	case GameState::LoseScreen:
		m_stLoseScreen.OnProcessEvents(t_event);
		break;
	default:
		break;
	}
}
/// <summary>
/// Temporary handling of input to switch between states using F keys
/// </summary>
/// <param name="t_event">Current event copied to if statements</param>
void Game::processEventsTempKeys(sf::Event t_event)
{
	if (sf::Keyboard::F1 == t_event.key.code)
	{
		setGameState(GameState::SplashScreen);
	}
	if (sf::Keyboard::F2 == t_event.key.code)
	{
		setGameState(GameState::MainMenu);
	}
	if (sf::Keyboard::F3 == t_event.key.code)
	{
		setGameState(GameState::Gameplay);
	}
	if (sf::Keyboard::F4 == t_event.key.code)
	{
		setGameState(GameState::GameplayPause);
	}
	if (sf::Keyboard::F5 == t_event.key.code)
	{
		setGameState(GameState::InvWeapons);
	}
	if (sf::Keyboard::F6 == t_event.key.code)
	{
		setGameState(GameState::InvMedals);
	}
	if (sf::Keyboard::F7 == t_event.key.code)
	{
		setGameState(GameState::InvMap);
	}
	if (sf::Keyboard::F8 == t_event.key.code)
	{
		setGameState(GameState::MedalDisplay);
	}
	if (sf::Keyboard::F9 == t_event.key.code)
	{
		setGameState(GameState::WinScreen);
	}
	if (sf::Keyboard::F10 == t_event.key.code)
	{
		setGameState(GameState::LoseScreen);
	}
}

#endif
