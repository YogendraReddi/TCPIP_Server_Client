#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
void main()
{
        int sfd,nsfd,len;
        struct sockaddr_in server_id,client_id;
        sfd=socket(AF_INET,SOCK_STREAM,0);
        if(sfd<0)
        {
                perror("socket");
                return;
        }
        server_id.sin_family=AF_INET;
        server_id.sin_port=htons(8000);
        server_id.sin_addr.s_addr=inet_addr("0.0.0.0");
        len=sizeof(server_id);
        if(connect(sfd,(struct sockaddr*)&server_id,len)<0)
        {
                perror("connect");
                return;
        }
        char a[20]="heloo hi";
        write(sfd,a,strlen(a));
        printf("server connected:\n");
}
