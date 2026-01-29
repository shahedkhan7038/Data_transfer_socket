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

#define SERVER_IP "0.0.0.0" 
//#define SERVER_IP "192.168.108.148"
#define SERVER_PORT 6623

int main(int argc,char *argv[])
{
	if(argc!=2)
	{
		printf("give file name while executing this like <executable> <filename> \n");
		exit(0);
	}

	int fd;			//file descriptor of file to copy
	char str2[50];
	char str[4096];


	int serv_fd,cli_fd;
	struct sockaddr_in serv,client;
	socklen_t len;
	
	//variables related to file info
	struct stat statbuf;
	memset(&statbuf,0,sizeof(statbuf));

	//taking the file information such as its size and name	
	stat(argv[1],&statbuf);
	float size_MB = statbuf.st_size*1.0/(1024*1024); //on reciver side we've check available size ...not yet done


	//code to take the file name	
	char *slash = strrchr(argv[1],'/');
	char *filename = slash?(slash+1):argv[1];
	strcpy(str2,filename);

	printf("file name : %s\n",str2);											//need to remove this just for testing used 
	printf("file size : %.2f MB\n",size_MB);									//need to remove this just for testing used 


	//1.server socket
	serv_fd = socket(AF_INET,SOCK_STREAM,0);

	//2.bind server
	memset(&serv,0,sizeof(serv));
	serv.sin_family = AF_INET;
	serv.sin_port = htons(SERVER_PORT);
//	strcpy(serv.sun_path,SOCKET_PATH);
	inet_aton(SERVER_IP,&serv.sin_addr);
	bind(serv_fd,(struct sockaddr *)&serv,sizeof(serv));

	//3.listen server
	listen(serv_fd,5);
	
	printf("waiting for reciever to connect ........\n");

	//6.accept client
	memset(&client,0,sizeof(client));
	len = sizeof(client);
	cli_fd = accept(serv_fd,(struct sockaddr *)&client,&len);

	printf("connected\n");

//	do
//	{
//		write(cli_fd,str2,sizeof(str2));	
		//open file and copy the data to buffer to send it over network
		fd = open(argv[1],O_RDONLY);
		if(fd < 0)
		{
			printf("failed to open file \n");
			exit(1);
		}



		//7.write to client
		write(cli_fd,str2,sizeof(str2));  //sending file name 
		//printf("server : ");
		//fgets(str,sizeof(str),stdin);
		
		//read data from file
		size_t read_cnt = 0;
		while((read_cnt = read(fd,str,4096)) > 0)
		{
			write(cli_fd,str,read_cnt);
			memset(str,0,4096);
		}

		//this has added to stop the communication
//		strcpy(str,"bye");
//		write(cli_fd,str,sizeof(str));

		//close the file
		close (fd);

		printf("Send successfully!!!\n");

/*
		//10.read from client
		read(cli_fd,str,sizeof(str));
		printf("client : %s\n",str);
*/


//	}while(strcmp(str,"bye\n")!=0);
	
	//11.close client socket
	close(cli_fd);

	//12.shutdown server
	shutdown(serv_fd,SHUT_RDWR);

	return 0;
}
