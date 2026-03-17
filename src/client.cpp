

#include "../include/irc.hpp"
#include "../include/client.hpp"

Client::Client() : fd(-1), isOperator(false), registered(false), logedin(false)
{}

Client::Client(std::string nickname, std::string username, int fd)
{
    this->fd = fd;
    this->isOperator = false;
    this->registered = false;
    this->nickname = nickname;
    this->logedin = false;
    this->username = username;
    this->buffer = "";
    this->ip = "";
}

Client::Client(const Client &other)
{
    *this = other;
}

Client::~Client() {}
Client &Client::operator=(Client const &other){
    if(this != &other)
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
	return (*this);
}

int Client::GetFd(){return this->fd;}
bool Client::GetRegistered(){return registered;}
bool Client::GetInvited(std::string &channelName){
    for(size_t i = 0; i < channels.size(); i++){
        if(this->channels[i] == channelName)
            return true;
    }
    return false;
}
std::string Client::GetNickname(){return this->nickname;}
bool Client::GetLogedin(){return this->logedin;}
std::string Client::GetUsername(){return this->username;}
std::string Client::GetIp(){return this->ip;}
std::string Client::GetBuffer(){return this->buffer;}
std::string Client::GetHostName(){
    std::string hostName = this->GetNickname() + "!" + this->GetUsername();
    return hostName;
}

void Client::SetFd(int fd){this->fd = fd;}
void Client::SetNickname(std::string& nickname){this->nickname = nickname;}
void Client::SetLogedin(bool value){this->logedin = value;}
void Client::SetUsername(std::string &username){this->username = username;}
void Client::SetRegistered(bool Registered){this->registered = Registered;}
void Client::SetBuffer(std::string received){this->buffer = received;}
void Client::SetIp(std::string ipadd){this->ip = ipadd;}

void Client::ClearBuffer(){buffer.clear();}
void Client::AddChannelInvitation(std::string &channelName){
    this->channels.push_back(channelName);
}
void Client::RmvChannelInvitation(std::string &channelName){
    for(size_t i = 0; i < this->channels.size(); i++){
        if(this->channels[i] == channelName)
        { this->channels.erase(this->channels.begin() + i); return;}
        //erase:remove from the vector either a single element or a range of elements 
    }
}

void	Client::AppendBuffer(const std::string &received)
{
	this->buffer+= received;
}
