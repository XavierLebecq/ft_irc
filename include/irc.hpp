/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   irc.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 16:58:08 by agleizes          #+#    #+#             */
/*   Updated: 2026/02/19 14:28:50 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef IRC_HPP
# define IRC_HPP

# include <cstring>			// For memset function
# include <iostream>		// For std::cout, std::cerr
# include <vector>			// For std::vector
# include <sys/socket.h>	// For socket functions
# include <sys/types.h>		// For socket functions too
# include <netinet/in.h>	// For sockaddr_in
# include <fcntl.h>			// For fcntl function
# include <unistd.h>		// For close function
# include <arpa/inet.h>		// For inet_ntoa function
# include <poll.h>			// For poll function
# include <csignal>			// For signal functions
# include <stdlib.h>		// For atoi function

# include "colors.hpp"
# include "client.hpp"
# include "server.hpp"

#endif
