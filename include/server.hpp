/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 16:09:29 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/02 13:22:26 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

# include "irc.hpp"

class Client;
class Channel;

class Server
{
	private:
		int							port;
		int							server_fd;
		static bool					SignalReceived;
		std::string					password;
		std::vector<Client>			Clients;
		std::vector<Channel>		Channels;
		std::vector<struct pollfd>	fds;
		struct sockaddr_in			address;
		struct sockaddr_in			client_address;
		struct pollfd				new_client;


	public:
		Server();

		Server(const Server &other);

		~Server();

		Server &operator=(const Server &other);

		// Getters
		static bool					isBotfull;
		int 						GetFd();
		int 						GetPort();
		std::string					GetPassword();
		Client						*GetClient(int fd);
		Client						*GetClient(std::string nickname);
		Channel						*GetChannel(std::string channel_name);

		// Setters
		void						SetFd(int server_fd);
		void						SetPort(int port);
		void						SetPassword(std::string password);
		void						AddClient(Client client);
		void						AddChannel(Channel channel);
		void						AddFds(pollfd fd);
		void						set_username(std::string username, int fd);
		void						set_nickname(std::string nickname, int fd);

		// Remove
		void						RemoveClient(int fd);
		void						RemoveChannel(std::string channel_name);
		void						RemoveFds(int fd);
		void						RemoveClientFromChannels(int fd);

		// Send errors
		void						SendError(int code, std::string clientname, int fd, std::string message);
		void						SendError(int code, std::string clientname, std::string channelname, int fd, std::string message);
		void						_sendReponse(std::string response, int fd);

		// Close signal
		static void					SignalHandler(int signal);
		void						close_fds();

		// Server methods
		void						init(int port, std::string password);
		void						AcceptClient();
		void						set_server_socket();
		void						ReceiveData(int fd);

		// Parsing commands
		std::vector<std::string>	split_recivedBuffer(std::string str);
		std::vector<std::string>	split_cmd(std::string &str);
		void						parse_cmd(std::string &cmd, int fd);

		// Command Authentication
		// bool						BypassForBot(std::string cmd, int fd);
		bool						NotRegistered(int fd);
		bool						nickNameInUse(std::string &name);
		bool						isNicknameValid(std::string &name);
		void						clent_authen(int fd, std::string passworld);

		// Command JOIN
		void						JOIN(std::string cmd, int fd);
		int							SplitJoinCmd(std::vector<std::pair<std::string, std::string> > &token, std::string cmd, int fd);
		void						ExistChannel(std::vector<std::pair<std::string, std::string> > &token, int i, int j, int fd);
		void						NotExistChannel(std::vector<std::pair<std::string, std::string> > &token, int i, int fd);
		int							SearchForClient(std::string nickname);

		// Command PART
		void						PART(std::string cmd, int fd);
		int							SplitPartCmd(std::string cmd, std::vector<std::string> &tmp, std::string &reason, int fd);

		// Command KICK
		void						KICK(std::string cmd, int fd);
		int							SplitKickCmd(std::string cmd, std::vector<std::string> &tmp, std::string &user, int fd);

		// Command PRIVMSG
		void						PRIVMSG(std::string cmd, int fd);
		void						CheckForChannels_Clients(std::vector<std::string> &tmp, int fd);

		// Command QUIT
		void						QUIT(std::string cmd, int fd);

		// Command MODE
		void						mode_cmd(std::string &cmd, int fd);
		std::string					invite_only(Channel *channel, std::string chain);
		std::string					topic_restricted(Channel *channel, char opera, std::string chain);
		// je dois finir ici pour les autres modes
};

#endif
