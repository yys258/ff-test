/*******************************************************************************
 * Copyright (c) 2014 IBM Corp.
 *
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Eclipse Public License v1.0
 * and Eclipse Distribution License v1.0 which accompany this distribution.
 *
 * The Eclipse Public License is available at
 *    http://www.eclipse.org/legal/epl-v10.html
 * and the Eclipse Distribution License is available at
 *   http://www.eclipse.org/org/documents/edl-v10.php.
 *
 * Contributors:
 *    Ian Craggs - initial API and implementation and/or initial documentation
 *    Sergio R. Caprile - "commonalization" from prior samples and/or documentation extension
 *******************************************************************************/

#include <sys/types.h>
extern void APP_TRACE(const char *format,...);

#if !defined(SOCKET_ERROR)
	/** error in socket operation */
	#define SOCKET_ERROR -1
#endif

#if defined(WIN32)
/* default on Windows is 64 - increase to make Linux and Windows the same */
#define FD_SETSIZE 1024
#include <winsock2.h>
#include <ws2tcpip.h>
#define MAXHOSTNAMELEN 256
#define EAGAIN WSAEWOULDBLOCK
#define EINTR WSAEINTR
#define EINVAL WSAEINVAL
#define EINPROGRESS WSAEINPROGRESS
#define EWOULDBLOCK WSAEWOULDBLOCK
#define ENOTCONN WSAENOTCONN
#define ECONNRESET WSAECONNRESET
#define ioctl ioctlsocket
#define socklen_t int
#else
#define INVALID_SOCKET SOCKET_ERROR
#include <sys/socket.h>
#include <sys/param.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#endif

#if defined(WIN32)
#include <Iphlpapi.h>
#else
#include <sys/ioctl.h>
#include <net/if.h>
#endif

/**
This simple low-level implementation assumes a single connection for a single thread. Thus, a static
variable is used for that connection.
On other scenarios, the user must solve this by taking into account that the current implementation of
MQTTPacket_read() has a function pointer for a function call to get the data to a buffer, but no provisions
to know the caller or other indicator (the socket id): int (*getfn)(unsigned char*, int)
*/
static int mysock = INVALID_SOCKET;


int transport_sendPacketBuffer(int sock, unsigned char* buf, int buflen)
{
	int rc = 0;
	rc = write(sock, buf, buflen);
	return rc;
}


int transport_getdata(unsigned char* buf, int count)
{

	//APP_TRACE("transport_getdata:%d\n",mysock);
	errno = 0;
	int rc = recv(mysock, buf, count, 0);
	//printf("received %d bytes count %d\n", rc, (int)count);

	//APP_TRACE("rc:%d, ************** errno:%d",rc,errno);

	//APP_TRACE("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d",
	//	EAGAIN , EWOULDBLOCK,EBADF,ECONNREFUSED,EFAULT,EINTR,EINVAL,ENOMEM,ENOTCONN,ENOTSOCK);

#if 1	//测试ping超时,断网等网络异常情况
	if( rc < 0 && errno != 11 )
	{
		APP_TRACE("transport_getdata errno:%d",errno);
		return -3;
	}
	else
		if(rc==0)
		{
			APP_TRACE("*** connection closed by server!");//maybe endian problem
			return -2;
		}
#endif

	return rc;
}

int transport_getdatanb(void *sck, unsigned char* buf, int count)
{
	int sock = *((int *)sck); 	/* sck: pointer to whatever the system may use to identify the transport */
	/* this call will return after the timeout set on initialization if no bytes;
	   in your system you will use whatever you use to get whichever outstanding
	   bytes your socket equivalent has ready to be extracted right now, if any,
	   or return immediately */
	int rc = recv(sock, buf, count, 0);	
	if (rc == -1) {
		/* check error conditions from your system here, and return -1 */
		return 0;
	}
	return rc;
}

//not ok, don't use!
int timeout_connect(int fd, const struct sockaddr *addr,
                   socklen_t addrlen)
{

	//APP_TRACE("timeout_connect........");
	
	int ret = -1;
	int flags = fcntl(fd,F_GETFL,0);
	
	fcntl(fd,F_SETFL,flags | O_NONBLOCK);
	
	int n = connect(fd,(struct sockaddr*)&addr,sizeof(struct sockaddr));

	//APP_TRACE("connect ret :%d",n);
	
	if(n < 0)
	{  // EINPROGRESS表示connect正在尝试连接
		if(errno != EINPROGRESS && errno != EWOULDBLOCK)
		{
			//APP_TRACE("errno != EINPROGRESS EWOULDBLOCK........");
			return ret;
		}

		struct timeval tv;
		tv.tv_sec = 10;
		tv.tv_usec = 0;
		fd_set wset;
		FD_ZERO(&wset);
		FD_SET(fd,&wset);
		n = select(fd+1,NULL,&wset,NULL,&tv);
		if(n < 0)
		{ // select出错
		    APP_TRACE("socket select error");
		    close(fd);
		    return ret;
		}
		else if (0 == n)
		{ // 超时
		    APP_TRACE("connect Timeout.");
		    close(fd);
		    return ret;
		}
		else
		{  // 连接成功
		    APP_TRACE("--> socket connected.");
		}
	}

	fcntl(fd,F_SETFL,flags & ~O_NONBLOCK);  // 设为阻塞模式

	return 0;
}

#include <time.h>
int ConnectWithTimeLimit(int *sockfd,int iRetryTimes,int iRetryInterval,struct sockaddr_in host)/*(struct sockaddr_in *)addrDst*/ 
{
	int i; 
	int iRet=-1;
	int status=-1;
	//struct hostent *hp;
	//struct sockaddr_in host;
	int	err; 
    int errlen; 

	struct timeval timeout={3,0};
    fd_set mask;

	

	/* O_NDELAY = FNDELAY = O_NONBLOCK */ 

	int flags = fcntl(*sockfd,F_GETFL,0);
	
	//fcntl(*sockfd,F_SETFL,flags | O_NONBLOCK);
	
	if(fcntl(*sockfd,F_SETFL,flags | O_NDELAY) < 0 ) 	/* non_block socket */ 
	{ 
		APP_TRACE("set sock non_block error"); 
		APP_TRACE("fcntl err");
		goto connect_out;
	} 
	
	for(i=0;i<iRetryTimes;i++)
	{ 	
        errno=0;
		usleep(20000);

		status=connect(*sockfd,(struct sockaddr *)&host,sizeof(host)); 
		if(-1==status)
		{
			if(EINPROGRESS!=errno)
			{
				continue;
			}
		}

		timeout.tv_sec=iRetryInterval; 
		timeout.tv_usec=0; 		/* timeout value*/ 
		FD_ZERO( & mask); 
		FD_SET(*sockfd,& mask);
		status=select(*sockfd+1,(fd_set *)0, &mask, (fd_set *)0,& timeout); 

		switch(status) 
		{ 
			case -1: 
				APP_TRACE("select err");
//				goto connect_fail;
				break;				
				
			case 0: 				/* connect timeout */ 
				APP_TRACE("connect tmout"); 
//				goto connect_fail;
				break;				

			default: 			/*success */ 
				if( FD_ISSET(*sockfd,&mask) ) 
				{ 
					err=1; 
#ifdef HAVE_QCA9531
					socklen_t len;
					len = sizeof (err);
					getsockopt(*sockfd,SOL_SOCKET,SO_ERROR,(void *)&err,&len);
#else
					errlen=1; 
					getsockopt(*sockfd,SOL_SOCKET,SO_ERROR,(char*)&err,(socklen_t *)&errlen); 
#endif
					if(err==0)
					{
						iRet=1;
						
						struct tm *ptm;
						time_t t;
						char  last_online[50];
						t = time(NULL);
						ptm = localtime(&t); 
						sprintf(last_online,"%04d-%02d-%02d %02d:%02d:%02d",
							1900+ptm->tm_year, ptm->tm_mon + 1,ptm->tm_mday,ptm->tm_hour,ptm->tm_min,ptm->tm_sec);
						
						APP_TRACE("%s, connected",last_online);
						goto connect_out;
					}
				} 
                break;
		}//switch
	}//for
connect_out:

	fcntl(*sockfd,F_SETFL,flags & ~O_NDELAY);


	return (iRet);
}

/**
return >=0 for a socket descriptor, <0 for an error code
@todo Basically moved from the sample without changes, should accomodate same usage for 'sock' for clarity,
removing indirections
*/



int transport_open(char* addr, int port)
{
int* sock = &mysock;
	int type = SOCK_STREAM;
	struct sockaddr_in address;
#if defined(AF_INET6)
	struct sockaddr_in6 address6;
#endif
	int rc = -1;
#if defined(WIN32)
	short family;
#else
	sa_family_t family = AF_INET;
#endif
	struct addrinfo *result = NULL;
	struct addrinfo hints = {0, AF_UNSPEC, SOCK_STREAM, IPPROTO_TCP, 0, NULL, NULL, NULL};
	static struct timeval tv;

	*sock = -1;
	if (addr[0] == '[')
	  ++addr;

	// it may take a long time !
	if ((rc = getaddrinfo(addr, NULL, &hints, &result)) == 0)
	{
		struct addrinfo* res = result;

		/* prefer ip4 addresses */
		while (res)
		{
			if (res->ai_family == AF_INET)
			{
				result = res;
				break;
			}
			res = res->ai_next;
		}

#if defined(AF_INET6)
		if (result->ai_family == AF_INET6)
		{
			address6.sin6_port = htons(port);
			address6.sin6_family = family = AF_INET6;
			address6.sin6_addr = ((struct sockaddr_in6*)(result->ai_addr))->sin6_addr;
		}
		else
#endif
		if (result->ai_family == AF_INET)
		{
			address.sin_port = htons(port);
			address.sin_family = family = AF_INET;
			address.sin_addr = ((struct sockaddr_in*)(result->ai_addr))->sin_addr;
		}
		else
			rc = -1;

		freeaddrinfo(result);
	}

	if (rc == 0)
	{
		*sock =	socket(family, type, 0);
		
		if (*sock != -1)
		{
#if defined(NOSIGPIPE)
			int opt = 1;

			if (setsockopt(*sock, SOL_SOCKET, SO_NOSIGPIPE, (void*)&opt, sizeof(opt)) != 0)
				Log(TRACE_MIN, -1, "Could not set SO_NOSIGPIPE for socket %d", *sock);
#endif

			if (family == AF_INET)
			{
				//APP_TRACE("AF_INET");
				//rc = connect(*sock, (struct sockaddr*)&address, sizeof(address));

				rc = ConnectWithTimeLimit(sock,1,1,address);

				//rc = timeout_connect(*sock, (struct sockaddr*)&address, sizeof(address));

				if( rc < 0 )
				{
					close(*sock);
					mysock = INVALID_SOCKET;
				}
			}
	#if defined(AF_INET6)
			else
			{
				//APP_TRACE("AF_INET6");
				rc = connect(*sock, (struct sockaddr*)&address6, sizeof(address6));
				//rc = timeout_connect(*sock, (struct sockaddr*)&address6, sizeof(address6));
			}
	#endif
		}
	}

	if (mysock == INVALID_SOCKET)
		return rc;

	tv.tv_sec = 0;  /* 1 second Timeout */
	tv.tv_usec = 500000;  
	setsockopt(mysock, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv,sizeof(struct timeval));
	return mysock;
}

int transport_close(int sock)
{
	int rc;

	rc = shutdown(sock, SHUT_WR);
	rc = recv(sock, NULL, (size_t)0, 0);
	rc = close(sock);

	return rc;
}
