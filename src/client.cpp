

#include "../include/irc.hpp"
#include "../include/client.hpp"

Client::Client() : fd(-1), isOperator(false), registered(false), logedin(false)
{}

Client::Client(std::string nickname, std:;string username, int fd)
{
    this->fd = -1;
    this->isOperator = false;
    this->registered = false;
    this->nickname = "";
    this->logedin = false;
    this->username = "";
    this->buffer = "";
    this->ip = "";
}

Client::Client(const Client &other)
{
    *this = other;
}

Client::~Client() {}
Client &Client::operator=(Client const &other){
    if(this != *other)
    {
        this->fd = other.fd;
        this->isOperator= other.isOperator;
        this->registered = other.registered;
        this->nickname = other.nickname;
        this->logedin = other.logedin;
        this->username = other.username;
        this->buffer = other.buffer;
        this->ip = other.ip;
        this->channels = other.channels;
    }
}

int Client::GetFd(){return this->fd;}
bool Client::getRegistered(){return registered;}
bool Client::getInvited(std::string &channelName){
    for(size_t i = 0; i < channels.size(); i++){
        if(this->channels[i] == channelName)
            return true;
    }
    return false;
}
std::string Client::GetNickname(){return this->nickname;}
bool Client::GetLogedin(){return this->logedin;}
std::string Client::getUsername(){return this->username;}
std::string Client::getIp(){return this->ip;}
std::string Client::getBuffer(){return this->buffer;}
std::string Client::getHostName(){
    std::string hostName = this->getNickname() + "!" + this->getUsername();
    return hostName;
}

void Client::SetFd(int fd){this->fd = fd;}
void Client::SetNickname(std::string nickname){this->nickname = nickname;}
void Client::setLogedin(bool value){this->logedin = value;}
void Client::setUsername(std::string &username){this->username = username;}
void Client::setRegistered(bool Registered){this->registered = Registered;}
void Client::setBuffer(std::string received){this->buffer = received;}
void Client::setIp(std::string ipadd){this->ip = ipadd;}

void Client::clearBuffer(){buffer.clear();}
void Client::AddChannelInvitation(std::string &channelName){
    channels.push_back(channelName);
}
void Client::RmvChannelInvitation(std::string &channelName){
    for(size_t i = 0; i < this->channels.size(); i++){
        if(this->channels[i] == channelName)
        { this->channels.erase(this->channels.begin() + 1); return;}
    }
}