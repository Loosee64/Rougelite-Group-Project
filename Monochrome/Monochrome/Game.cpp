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



sf::View Game::getCamera()
{
	return m_camera;
}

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
	
	sf::Vector2f doorBounds = {m_doors[0].getGlobalBounds().width, m_doors[0].getGlobalBounds().width};
	sf::Vector2f firstDoorPos = { SCREEN_WIDTH - doorBounds.x, SCREEN_HEIGHT + doorBounds.y };
	firstDoorPos /= 2.f;
	m_doors[0].setPosition(firstDoorPos.x, 0.f);
	m_doors[1].setPosition(firstDoorPos.x + SCREEN_WIDTH, 0.f);
	// m_doors[2].setOrigin(0.f, m_doors[2].getLocalBounds().height);
	// m_doors[3].setOrigin(0.f, m_doors[3].getLocalBounds().width);
	m_doors[4].setPosition(0.f, firstDoorPos.y);
	m_doors[5].setPosition(0.f, firstDoorPos.y + SCREEN_HEIGHT);
	// m_doors[6].setOrigin(m_doors[6].getLocalBounds().width, 0.f);
	// m_doors[7].setOrigin(m_doors[7].getLocalBounds().width, 0.f);
	moveDoors();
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
	if (sf::Keyboard::Escape == t_event.key.code)
	{
		m_exitGame = true;
	}
}

/// <summary>
/// Update the game world
/// </summary>
/// <param name="t_deltaTime">time interval per frame</param>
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
	bullet.update(m_window, detective.getPosition(), detective.getHealth(), m_offset);
	//updateCamera(detective.getPosition()); RoB commented out
	//if (bullet.getFrames() == 1)
	//{
	//	//detective.shootingDamage(bullet.getWeapon()); //(disabled to make testing easier)
	//}
	checkCollisions();
	if (m_boomFinish == 1) {
		m_boomFinish = boomEffect(m_boomPos, bullet.getBoom(), 1, 100);
	}
	blinker.update();
	crawler.update();

	blinker.checkBounds(bullet.getHitBox());
}


 
/// <summary>
/// draw the frame and then switch buffers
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
	m_window.draw(bullet.getBoom());
	// m_window.draw(upStation.getBody());
	m_window.draw(detective.getSprite());
	m_window.draw(bullet.getSprite());
	m_window.draw(blinker.getBody());
	m_window.draw(bullet.getFlames());
}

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
/// moves between randomly generated rooms
/// </summary>
void Game::moveRoom()
{
	canMoveRoom--; // decrement each frame
	bool roomEmpty = false; // true if room player is attempting to move to isn't empty
	sf::Vector2i attemptRoom = roomPos; // room player is trying to move to
	const int curRoomIndex = { roomPos.y * MAX_COL + roomPos.x };
	const sf::Vector2f roomBounds{ m_roomsArray[curRoomIndex].getSize() };
	const sf::FloatRect playerBounds = detective.getHitBox();

	if (playerBounds.left > SCREEN_WIDTH) {
		attemptRoom.x++;
	}
	if (playerBounds.top > SCREEN_HEIGHT) {
		attemptRoom.y++;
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
	int attemptIndex = attemptRoom.y * MAX_COL + attemptRoom.x;
	roomEmpty = m_roomsArray[attemptIndex].getRoom() == RoomType::Null; // check if room isn't empty
	if (m_roomsArray[attemptIndex].getSourceRoom() != -1) {
		attemptIndex = m_roomsArray[attemptIndex].getSourceRoom();
		attemptRoom = { attemptIndex % MAX_COL, attemptIndex / MAX_ROW };
		roomEmpty = false;
	}

	// check if player can move into the room
	if (canMoveRoom <= 0 && !roomEmpty) {
		roomPos = attemptRoom; // set vector position to desired position
		moveDoors();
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

void Game::moveDoors()
{
	const sf::Vector2f curRoomSize = m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getSize();
	const sf::Vector2f doorBounds = { m_doors[0].getGlobalBounds().width, m_doors[0].getGlobalBounds().width };
	sf::Vector2f firstDoorPos = { SCREEN_WIDTH + doorBounds.x, SCREEN_HEIGHT - doorBounds.y};
	firstDoorPos /= 2.f;

	m_doors[2].setPosition(firstDoorPos.x, curRoomSize.y);
	m_doors[3].setPosition(firstDoorPos.x + SCREEN_WIDTH, curRoomSize.y);
	m_doors[6].setPosition(curRoomSize.x, firstDoorPos.y);
	m_doors[7].setPosition(curRoomSize.x, firstDoorPos.y + SCREEN_HEIGHT);
}

void Game::checkCollisions()
{
	if (blinker.getHitBox().intersects(detective.getHitBox())) {
		detective.damage();
	}
	if (bullet.getHitBox().intersects(blinker.getHitBox())) {
		if (bullet.getWeapon() != Weapon::Revolver2 && bullet.getWeapon() != Weapon::Pipe && bullet.getWeapon() != Weapon::Pipe2)
		{
			bullet.setInactive();
			bullet.renderBoom(true);
		}
		std::cout << "Blinker hit\n";
		if (bullet.getWeapon() == Weapon::Shotgun2)
		{
			m_boomFinish = 1;
			m_boomPos = bullet.getPosition();
		}
	}
	m_playerSafePos = detective.getPosition();
	const int roomIndex = roomPos.y * MAX_COL + roomPos.x;
	const int objInRoom = m_roomsArray[roomIndex].getNumObj();
	if (objInRoom == 0)
	{
		return;
	}
	for (int i = 0; i < objInRoom; i++) {
		if (detective.getHitBox().intersects(m_roomsArray[roomIndex].getRoomObj(i)))
		{
			detective.setPosition(m_playerSafePos);
			//bullet.setWeaponsArray(upStation.getType());
			//if (upStation.getType() == 3)
			//{
			//	detective.upgradeHealth();
			//}
			//upStation.setInactive();
		}
	}
}


void Game::playerMovement()
{
	sf::Vector2f moveAmount{ 0.f, 0.f };
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		moveAmount += detective.move(Direction::North);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		moveAmount += detective.move(Direction::South);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		moveAmount += detective.move(Direction::West);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		moveAmount += detective.move(Direction::East);
	}
	moveAmount = normaliseMove(moveAmount, float(detective.getSpeed()));
	const sf::Vector2f desiredPos(moveAmount + detective.getPosition());
	const sf::Vector2f playerSize = { detective.getHitBox().width / 2.f, detective.getHitBox().height / 2.f };
	if (!borderCheck(sf::Vector2f{ desiredPos.x, detective.getPosition().y }, playerSize)) {
		moveAmount.x = 0.f;
	}
	if (!borderCheck(sf::Vector2f{detective.getPosition().x, desiredPos.y}, playerSize)) {
		moveAmount.y = 0.f;
	}
	detective.moveBy(moveAmount);
}

sf::Vector2f Game::normaliseMove(sf::Vector2f t_vector, float t_speed)
{
	float normalise = 0.f;
	normalise = t_speed / sqrtf((t_vector.x * t_vector.x) + (t_vector.y * t_vector.y));
	if (normalise < t_speed) {
		t_vector = t_vector * normalise;
	}
	return t_vector;
}

bool Game::borderCheck(sf::Vector2f t_pos, sf::Vector2f t_distFromO)
{
	if (checkDoors(t_pos, t_distFromO)) { return true; }
	const sf::Vector2f distFromEdge{ t_distFromO.x + float(WALL_BUFFER), t_distFromO.y + float(WALL_BUFFER)};
	const sf::Vector2f roomEdge{ m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getSize() };

	if (t_pos.x > roomEdge.x - distFromEdge.x)
	{
		return false;
	}
	if (t_pos.x <= distFromEdge.x)
	{
		return false;
	}
	if (t_pos.y > roomEdge.y - distFromEdge.y)
	{
		return false;
	}
	if (t_pos.y <= distFromEdge.y)
	{
		return false;
	}
	return true;
}

bool Game::checkDoors(sf::Vector2f t_pos, sf::Vector2f t_distFromO)
{
	const int doorPos = m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getDoorPositions();
	sf::FloatRect doorBounds;
	sf::Vector2f spriteEdge;

	spriteEdge = { t_pos.x, t_pos.y - t_distFromO.y };
	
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
	spriteEdge = { t_pos.x, t_pos.y + t_distFromO.y };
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
	spriteEdge = { t_pos.x - t_distFromO.x, t_pos.y };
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
	spriteEdge = { t_pos.x + t_distFromO.x, t_pos.y };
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
	return false;
}

int Game::boomEffect(sf::Vector2f t_target, sf::CircleShape t_body, float t_min, float t_max)
{
	float radius = t_body.getRadius();
	t_body.setOrigin(radius / 2.f, radius / 2.f);

	t_body.setPosition(t_target);
	if (radius < t_max && !m_maxBoomReached)
	{
		t_body.setRadius(radius+= 5);
	}
	if (radius >= t_max)
	{
		m_maxBoomReached = true;
	}
	if (radius > t_min && m_maxBoomReached)
	{
		t_body.setRadius(radius-=2);
	}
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

void Game::updateCamera(sf::Vector2f t_playerPos)
{
	sf::Vector2f camCenter = t_playerPos;
	const sf::Vector2f currentRoomSize = m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getSize();
	const sf::Vector2f camMidPoint = m_camera.getSize() / 2.f;

	std::cout << camCenter.y + camMidPoint.y << std::endl;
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
