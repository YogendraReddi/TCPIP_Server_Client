#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<string.h>
#include<arpa/inet.h>
//void client_info(struct sockaddr_in client_info){
///     printf("client port address:%d\n", ntohs(client_info.sin_port));
//      printf("client ip address: %s\n",inet_ntoa(client_info.sin_addr));
//}
void main(int argc,char **argv)
{
        if(argc!=3)
        {
                printf("Usage of portid and ip address\n");
                return;
        }
        int sfd,nsfd,len;
        struct sockaddr_in server_id,client_id;

        ////////// socket()
        sfd=socket(AF_INET,SOCK_STREAM,0);
        if(sfd<0)
        {
                perror("socket");
                return;
        }
        /// bind()1
        server_id.sin_family=AF_INET;
        server_id.sin_port=htons(atoi(argv[1]));
        server_id.sin_addr.s_addr=inet_addr(argv[2]);
        len=sizeof(server_id);

        if(bind(sfd,(struct sockaddr *)&server_id,len)<0)
        {
                perror("bind");
                return;
        }
        ///////////////////
        if(listen(sfd,5)<0)
        {
                perror("listen");
        }
        ////////////////////
        printf("before accept(waiting for he client..\n");
        nsfd=accept(sfd,(struct sockaddr*)&server_id,&len);
        if(nsfd<0)
        {
                perror("Accept");
                return;
        }
        printf("Client request accepted:\n");
        //client_info(client_id);
        /// read()
        char s[10];
        read(nsfd,s,sizeof(s));
        printf("peint client data:%s\n",s);
        //// close()
        close(sfd);
        close(nsfd);
}

