#include"headers.h"
int main(int argc , char **argv)
{
	int cfd,sfd,s;
	size_t len;
	char str[30];
	struct sockaddr_in saddr,caddr;
	socklen_t Ssize,Csize;

	puts("creating socket...");
	sfd=socket(AF_INET, SOCK_STREAM , 0);
	if(sfd==-1)
	{
		perror("socket");
		return 0;
	}
	perror("socket");

	saddr.sin_family=AF_INET;
	saddr.sin_port=htons(atoi(argv[1]));
	saddr.sin_addr.s_addr=inet_addr("0.0.0.0");
	Ssize=sizeof(saddr);

	puts("locval sddress assigning to the created socket...");
	if(bind(sfd,(const struct sockaddr *)&saddr,Ssize)==-1)
	{
		perror("bind");
		return 0;
	}
	perror("bind");

	puts("creating pending queue for incoming connections..."); 
	if(listen(sfd,1)==-1)
	{
		perror("listen");
		return 0;
	}
	perror("listen");

	Csize=sizeof(caddr);
	puts("waiting for new connection / clinet ....");
	cfd=accept(sfd,(struct sockaddr *)&caddr,&Csize);

	if(cfd==-1)
	{
		perror("accept");
		return 0;
	}
	perror("accept");

	printf("client IP:%s\n",inet_ntoa(caddr.sin_addr));
	printf("client port: %hu\n",ntohs(caddr.sin_port));





	puts("waiting for data to receive from client...");

	s=recv(cfd,str,sizeof(str),0);
	if(s==-1)
	{
		perror("recv");
		return 0;
	}
	else if(s==0)
	{
		perror("recv");
		return 0;
	}
	else
	{
		perror("recv");
	}

	len=strlen(str);


	puts("sending result to client....");
	s=send(cfd,&len,sizeof(len),0);
	if(s==-1)
	{
		perror("send");
		return 0;
	}
	else if(s==0)
	{
		perror("send");
		return 0;
	}
	else
	{
		perror("send");
	}

	close(sfd);
	close(cfd);
	return 0;
}
