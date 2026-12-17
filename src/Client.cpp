#include "Client.h"

void Client::connect()
{
	if (socket == nullptr)
	{
		socket = std::make_unique<sf::TcpSocket>();
	}

	auto ip = sf::IpAddress::resolve("127.0.0.1");

	if (!ip.has_value())
	{
		std::cout << "Failed to resolve IP address" << std::endl;
		return;
	}

	if (socket->connect(*ip, 53000) == sf::Socket::Status::Done)
	{
		std::cout << "You're connected \n \nClient Port: " << socket->getLocalPort() << std::endl;
		connected = true;
	}
	else
	{
		std::cout << "Failed to connect to 127.0.0.1:53000" << std::endl;
	}

	std::thread RunS_thread([&] {run(); });
	RunS_thread.detach();
}


void Client::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);


		if (connected)
		{
			str = "Client: " + str;
			socket->send(reinterpret_cast<char*>(str.data()), str.length());
		}
	}
}

void Client::run()
{
	running = true;
	std::thread input_thread([&] {input(); });
	input_thread.detach();

	while (running)
	{
		char static_buffer[1028];
		
		while (connected)
		{
			std::size_t recieved;
			sf::Socket::Status status = socket->receive(static_buffer, 1028, recieved);

			if (status == sf::Socket::Status::Disconnected)
			{
				connected = false;
				std::cout << "Clean Disconnect" << std::endl;
				socket->disconnect();
				break;
			}
			
			else
			{
				if (recieved < 1028) static_buffer[recieved] = '\0';
				std::cout << static_buffer << std::endl;
			}

		}
	}

}
