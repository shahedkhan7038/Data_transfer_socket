/*
Author		: Durrani Shaid Khan
Date		: 10/08/2023
*/
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<netinet/ip.h>
#include<sys/socket.h>
#include<sys/un.h>
#include<arpa/inet.h>
#include<sys/types.h>
#include<sys/stat.h>

//#define SOCKET_PATH "/tmp/khan_test"

//#define SERVER_IP "0.0.0.0" 
#define SERVER_IP "192.168.108.148"
#define SERVER_PORT 6623
int main()
{
	int cli_fd;
	struct sockaddr_in client;
	socklen_t len;

	//added variables
	int fd; 		//file descriptor
	char str[4096];
	char str2[50];



	//4.client socket
	cli_fd = socket(AF_INET,SOCK_STREAM,0);

	//5.connect socket
	memset(&client,0,sizeof(client));
	client.sin_family = AF_INET;
	client.sin_port = htons(SERVER_PORT);
	inet_aton(SERVER_IP,&client.sin_addr);
	//strcpy(client.sun_path,SOCKET_PATH);
	len = sizeof(client);
	connect(cli_fd,(struct sockaddr *)&client,len);
	

	//do
	//{
		//8.read from server
		//read the filename from sender and create file for that name
		read(cli_fd,str2,sizeof(str2));
		fd =open(str2,O_WRONLY|O_CREAT,0777);
		printf("connected to sender\n");

		size_t read_cnt = 0;
		while((read_cnt = read(cli_fd,str,4096)) > 0)
		{
//			if(strcmp(str,"bye")==0)
//				break;
			write(fd,str,read_cnt);
			memset(str,0,4096);
		}
	//	printf("server : %s\n",str);
	
		printf("Recieved Successfully!!!\n");

		close(fd);

	/*
		//9.write to server
		printf("client : ");
		fgets(str,sizeof(str),stdin);
		write(cli_fd,str,sizeof(str));
	*/
//	}while(strcmp(str,"bye\n")!=0);
	
	//14.close client fd
	close(cli_fd);

	return 0;
}
