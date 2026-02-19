/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 16:52:25 by agleizes          #+#    #+#             */
/*   Updated: 2026/02/19 21:32:54 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include "irc.hpp"

class Client
{
	private:
		int							fd;
		bool						isOperator;
		bool						registered;
		std::string					nickname;
		bool						logedin;
		std::string 				username;
		std::string 				buffer;
		std::string 				ip;
		std::vector<std::string>	channels;

	public:
		Client();
		Client(std::string nickname, std::string username, int fd);
		Client(const Client &other);

		~Client();

		Client &operator=(const Client &other);

		// Getters
		int GetFd();
		bool getRegistered();
		bool getInvited(std::string &channelName);
		std::string getNickname();
		bool GetLogedin();
		std::string getUsername();
		std::string getIp();
		std::string getBuffer();
		std::string getHostName();

		// Setters
		void SetFd(int fd);
		void setNickname(std::string &nickname);
		void SetLogedin(bool value);
		void setUsername(std::string &username);
		void SetRegistered(bool registered);
		void setBuffer(std::string received);
		void setRegistered(bool value);
		void setIp(std::string ipadd);

		// Other methods
		void clearBuffer();
		void AddChannelInvitation(std::string &channelName);
		void RmvChannelInvitation(std::string &channelName);
};

#endif
