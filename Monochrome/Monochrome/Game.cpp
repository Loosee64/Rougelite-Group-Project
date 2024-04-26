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

GameState Game::s_gameStateCur = GameState::SplashScreen;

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
	m_camera.setSize(SCREEN_WIDTH, SCREEN_HEIGHT);
	m_defaultCentre = m_window.getView().getCenter();

	setupFontAndText(); // load font 
	setupSprite(); // load texture
	setupRoomArray();

	setGameState(GameState::SplashScreen);
}

/// <summary>
/// default destructor we didn't dynamically allocate anything
/// so we don't need to free it, but mthod needs to be here
/// </summary>
Game::~Game(){}


/// <summary>
/// main game loop
/// update 60 times per second,
/// process update as often as possible and at least 60 times per second
/// draw as often as possible but only updates are on time
/// if updates run slow then don't render frames
/// </summary>
void Game::run()
{	
	
	sf::Clock clock;
	sf::Time timeSinceLastUpdate = sf::Time::Zero;
	const float fps{ 60.0f };
	sf::Time timePerFrame = sf::seconds(1.0f / fps); // 60 fps
	while (m_window.isOpen())
	{
		processEvents(); // as many as possible
		timeSinceLastUpdate += clock.restart();
		while (timeSinceLastUpdate > timePerFrame)
		{
			timeSinceLastUpdate -= timePerFrame;
			processEvents(); // at least 60 fps
			update(timePerFrame); //60 fps
		}
		render(); // as many as possible
	}
}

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
			processEventsStates(newEvent);
		}
	}
}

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
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) //Temp input for debugging
	{
		upStation.reset();
	}


	if (m_exitGame)
	{
		m_window.close();
	}

	updateStates(t_deltaTime);

	moveRoom();
	detective.update();
	playerMovement();
	bullet.update(m_window, detective.getPosition(), detective.getHealth(), m_offset);
	//updateCamera(detective.getPosition()); RoB commented out
	if (bullet.getFrames() == 1)
	{
		//detective.shootingDamage(bullet.getWeapon()); //(disabled to make testing easier)
	}
	checkCollisions();
	if (m_boomFinish == 1) {
		m_boomFinish = boomEffect(m_boomPos, bullet.getBoom(), 1, 100);
	}
	blinker.update();
	crawler.update();

	blinker.checkBounds(bullet.getHitBox());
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
/// draw the frame and then switch buffers
/// </summary>
void Game::render()
{
	//m_window.clear(sf::Color::White);
	//m_window.draw(m_welcomeMessage);
	//m_window.draw(m_logoSprite);
	
	m_window.clear(m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getRoom()); // temp clear the screen to the color of the room generated
	updateCamera(detective.getPosition());
	m_window.draw(bullet.getBoom());
	m_window.draw(upStation.getBody());
	m_window.draw(detective.getSprite());
	m_window.draw(bullet.getSprite());
	m_window.draw(blinker.getBody());
	m_window.draw(bullet.getFlames());
	m_window.draw(m_doors[0]);
	m_window.draw(m_doors[1]);
	m_window.draw(m_doors[2]);
	m_window.draw(m_doors[3]);

	renderStates(m_window); // Drawing State visuals  - usually hud and non-gameplay stuff
	
	m_window.display();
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
/// load the font and setup the text message for screen
/// </summary>
void Game::setupFontAndText()
{
	if (!m_ArialBlackfont.loadFromFile("ASSETS\\FONTS\\ariblk.ttf"))
	{
		std::cout << "problem loading arial black font" << std::endl;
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

	sf::Texture nullTexture;
	for (int i = 0; i < 4; i++) {
		m_doors[i].setTexture(nullTexture);
		m_doors[i].setTextureRect(sf::IntRect(0, 0, 32, 32));
		m_doors[i].setOrigin(16.f, 16.f);
	}
	m_doors[0].setPosition(SCREEN_WIDTH / 2.f, 20.f);
	m_doors[1].setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 20.f);
	m_doors[2].setPosition(20.f, SCREEN_HEIGHT / 2.f);
	m_doors[3].setPosition(SCREEN_WIDTH - 20.f, SCREEN_HEIGHT / 2.f);
}

/// <summary>
/// setup the room array
/// </summary>
void Game::setupRoomArray()
{
	roomPos = { 5, 3 }; // initialise room position
	m_roomsArray[roomPos.y * MAX_COL + roomPos.x].generateNew(false); // overwrite room with non-empty room
	for (int i = 0; i < MAX_ROW * MAX_COL; i++) {
		// check if room is empty (placeholder for minimap)
		if (m_roomsArray[i].getRoom() != sf::Color::Black) {
			std::cout << " (" << std::to_string(i % MAX_COL) << ", " << std::to_string(i / MAX_COL) << ")"; // display vector position of empty room
		}
	}
}

/// <summary>
/// moves between randomly generated rooms
/// </summary>
void Game::moveRoom()
{
	canMoveRoom--; // decrement each frame
	bool roomEmpty = false; // true if 
	sf::Vector2i attemptRoom = roomPos; // room player is trying to move to

	if (m_doors[0].getGlobalBounds().intersects(detective.getHitBox())) {
		if (roomPos.y > 0) {
			attemptRoom.y--; // room above current
		}
	}
	else if (m_doors[1].getGlobalBounds().intersects(detective.getHitBox())) {
		if (roomPos.y < MAX_ROW - 1) {
			attemptRoom.y++; // room below current
		}
	}
	else if (m_doors[3].getGlobalBounds().intersects(detective.getHitBox())) {
		if (roomPos.x < MAX_COL - 1) {
			attemptRoom.x++; // room to right of current
		}
	}
	else if (m_doors[2].getGlobalBounds().intersects(detective.getHitBox())) {
		if (roomPos.x > 0) {
			attemptRoom.x--; // room to left of current
		}
	}
	roomEmpty = m_roomsArray[attemptRoom.y * MAX_COL + attemptRoom.x].getRoom() == sf::Color::Black; // check if room isn't empty
	// check if player can move into the room
	if (canMoveRoom <= 0 && !roomEmpty) {
		roomPos = attemptRoom; // set vector position to desired position
		canMoveRoom = 20; // 20 frames
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::E)) {
		std::cout << roomPos.x << ", " << roomPos.y << std::endl; // check current vector position in room array
	}

	if (m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getRoom() == sf::Color::Blue)
	{
		upStation.spawn();
	}
	else
	{
		upStation.despawn();
	}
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
		}
		std::cout << "Blinker hit\n";
		if (bullet.getWeapon() == Weapon::Shotgun2)
		{
			m_boomFinish = 1;
			m_boomPos = bullet.getPosition();
		}
	}
	if (!detective.getSprite().getGlobalBounds().intersects(upStation.getBody().getGlobalBounds()))
	{
		m_playerSafePos = detective.getPosition();
	}
	else
	{
		detective.setPosition(m_playerSafePos);
		bullet.setWeaponsArray(upStation.getType());
		if (upStation.getType() == 3)
		{
			detective.upgradeHealth();
		}
		upStation.setInactive();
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
	moveAmount = normaliseMove(moveAmount);
	detective.moveBy(moveAmount);

	borderCheck();
}

sf::Vector2f Game::normaliseMove(sf::Vector2f t_vector)
{
	float normalise = 0.f;
	normalise = abs(sqrtf((t_vector.x * t_vector.x) + (t_vector.y * t_vector.y)));
	t_vector = t_vector / normalise;
	return t_vector;
}

void Game::borderCheck()
{
	sf::Vector2f location = detective.getPosition();
	sf::FloatRect spriteBounds = detective.getHitBox();

	if (location.x > SCREEN_WIDTH - spriteBounds.width / 2.f)
	{
		location.x = SCREEN_WIDTH - spriteBounds.width / 2.f;
	}
	if (location.x < spriteBounds.width / 2.f)
	{
		location.x = spriteBounds.width / 2.f;
	}
	if (location.y > SCREEN_HEIGHT - spriteBounds.height / 2.f)
	{
		location.y = SCREEN_HEIGHT - spriteBounds.height / 2.f;
	}
	if (location.y < spriteBounds.height / 2.f)
	{
		location.y = spriteBounds.height / 2.f;
	}
	detective.setPosition(location);
}

int Game::boomEffect(sf::Vector2f t_target, sf::CircleShape t_body, int t_min, int t_max)
{
	int radius = t_body.getRadius();
	t_body.setOrigin(radius / 2, radius / 2);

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

void Game::updateCamera(sf::Vector2f t_playerPos)
{
	sf::Vector2f camCenter = t_playerPos;
	sf::Vector2f currentRoomSize = m_roomsArray[roomPos.y * MAX_COL + roomPos.x].getSize();
	if (t_playerPos.x < float(SCREEN_WIDTH / 2))
	{
		camCenter.x = float(SCREEN_WIDTH) / 2.f;
	}
	else if (t_playerPos.x > currentRoomSize.x / 2.f)
	{
		camCenter.x = currentRoomSize.x / 2.f;
	}
	if (t_playerPos.y < float(SCREEN_HEIGHT / 2))
	{
		camCenter.y = float(SCREEN_HEIGHT) / 2.f;
	}
	else if (t_playerPos.y > currentRoomSize.y / 2.f)
	{
		camCenter.y = currentRoomSize.y / 2.f;
	}

	m_camera.setCenter(camCenter); // set view center
	m_offset = camCenter - m_defaultCentre; // set offset for bullet
	//std::cout << m_camera.getCenter().x << std::endl;
	
	m_window.setView(m_camera);
}