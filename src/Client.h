#pragma once

#include <SFML/Network.hpp>
#include <iostream>
#include <atomic>
#include <thread>

class Client
{

  public:

	void connect();
	void input();
	void run();
	void listen(sf::TcpSocket& c_socket);

	std::atomic<bool> running = false;
	std::atomic<bool> connected = false;

  private:

	std::unique_ptr<sf::TcpSocket> socket;

	
};
