
#ifndef _DLNA_SELECTIVEPUSH_H_
#define _DLNA_SELECTIVEPUSH_H_

#include "SMPType.h"

#define MAX_SOCKET_CNT 1
#define MAX_SP_NAME_LENGTH   36


#define SP_RESPONSE_OK        "Result_OK"
#define SP_RESPONSE_ERROR     "Result_Error"
#define SP_RESPONSE_SUB_ERROR "Sub-ErrorCode"

// SP_PROGRESS_STATE
#define SP_PROGRESS_START							  1 // 1%
#define SP_PROGRESS_COMPLETED						100 // 100%

#define SP_INVALID_SOCKET_HANDLE                     -1

typedef int  SOCKTYPE;

typedef enum _SP_SELECT_STATE {

    SP_SELECT_READABLE = 0,
    SP_SELECT_WRITABLE,
    SP_SELECT_ERROR

}SP_SELECT_STATE;

typedef enum _SP_PACKET_STATE {

    SP_PACKET_OK = 0,		 // valid packet.
    SP_PACKET_ERROR,		 // Error packet.
    SP_PACKET_INVALID,    // other device request packet.
    SP_PACKET_BYEBYE,		// byebye packet.

}SP_PACKET_STATE;

typedef struct _SP_PACKET_INFO {

	char Host_Name[20];
	char Host_Mac[20];
	char Host_Address[20];
	int Host_Port;

} SP_PACKET_INFO;

typedef enum
{
	SP_SOCKET_AF_INET = AF_INET

}SP_SocketAddrsFamily;

typedef enum
{
	/** Stream */
	SP_SOCKET_TYPE_STREAM = SOCK_STREAM,

	/** Datagram */
	SP_SOCKET_TYPE_DATAGRAM = SOCK_DGRAM

}SP_SocketType;

typedef enum
{
	/** IP */
	SP_IPPROTO_IP  =  IPPROTO_IP,

	/** TCP */
	SP_IPPROTO_TCP =  IPPROTO_TCP,

	/** UDP */
	SP_IPPROTO_UDP =  IPPROTO_UDP,

	/**  SOCKET  */
	SP_SOL_SOCKET =  SOL_SOCKET,

	/**  PROTO  */
	SP_SOL_PROTO  =  SOL_SOCKET

}SP_ProtoType;

typedef enum _SP_CONNECT_HANDLE {

    SP_FILETRANSFER_TCP_HANDLE = 0,         // use a file transfer handle.
    SP_SERVER_TCP_HANDLE,   					// use a server handle.

    SP_HANDLE_COUNT,

}SP_CONNECT_HANDLE;

typedef enum _SP_STATE_ID {

    SP_STATE_READY,
    SP_STATE_APP_CONNECT,
    SP_STATE_PROCESS,
    SP_STATE_SEND_CLOSE,
    SP_STATE_RECEIVING,

	// Just using file transfer handle.
	SP_STATE_SEND_NONE,	// file transfer prepare
	SP_STATE_SEND_READY,	// file transfer ready
	SP_STATE_SEND_START,	// file transfer start

    SP_STATE_CLOSE,

} SP_STATE_ID;

typedef struct _SP_SEND_HANDLER {

    unsigned char *Buff;
    char * hBuff;
    unsigned long long Length;
    int Result_SendProcess;
    SP_STATE_ID state;

	char *Buff_MP4; // send file buffer for MP4 file.
	HSMPFile m_fpFile; // file fd value for mp4 file.

	bool bSendResponse; // file transfer condition flag
} SP_SEND_HANDLER;

typedef enum _SP_FILE_TYPE {

    SP_FILE_JPG = 1,
    SP_FILE_MP4,
    SP_FILE_MPO,
    SP_FILE_SRW,

    SP_FILE_UNKNOWN,

} SP_FILE_TYPE;

typedef struct _FILEINFO {

    int is_connected;
	SP_FILE_TYPE file_type; // File Type
    char send_file_path[128]; // File full Path
    char send_file_name[MAX_SP_NAME_LENGTH]; // File name

} FILEINFO;

typedef struct _SelectivePush_INFO {

	FILEINFO info[ MAX_SOCKET_CNT ];
    SP_STATE_ID state;
	SP_SEND_HANDLER handle[MAX_SOCKET_CNT];
	SP_PACKET_INFO packet_info;

} SelectivePush_INFO;



void AddSPString(char *dest, const char *src);
void SP_String_Add_fmt(char *dest, const char *fmt, ... );

int SelectivePush_Init(void);
int SelectivePush_SendData( char *FilePath);
int SelectivePush_Close(void);
int SelectivePush_Terminate(void);
int SelectivePush_CreateServerTask(char *pDirs);
bool SelectivePush_Server_Close();
bool SelectivePush_Server_Init();

SP_PACKET_STATE SP_SetPacketInfo(unsigned char * packetBuff);
unsigned int SP_ReceiveProcess(SP_CONNECT_HANDLE type, unsigned char* revBuff, int retryCnt);
unsigned int SP_ReceiveServerProcess(SOCKTYPE type, unsigned char* revBuff, int retryCnt);
int SP_MakeSendInfo( SP_CONNECT_HANDLE type , char * hbuf , unsigned long long fileSize);
SP_FILE_TYPE getFileType( char* FilePath);

void Debug_SP_RevBuff(unsigned char *revBuff);



/* TCP socket ฐüทร api...*/
int Create_SPHandle_TCPSocket(SP_CONNECT_HANDLE type);
int Select_SPServer_TCPSocket(SOCKTYPE type);
int Select_SP_TCPSocket(SP_CONNECT_HANDLE type);
unsigned long Receive_SPServer_TCPSocket(SOCKTYPE type, char *revBuff);
unsigned long Receive_SP_TCPSocket(SP_CONNECT_HANDLE type, char *revBuff, int revMaxSize);
int Connect_SP_TCPSocket(SP_CONNECT_HANDLE type, unsigned long dstAddr, unsigned short dstPort, unsigned int timeout);
int CloseSPTCPSocket(SP_CONNECT_HANDLE type);
bool SP_SocketClose(SP_CONNECT_HANDLE type);
bool SP_FileTransfer_Condition_Check(SP_CONNECT_HANDLE type);
bool SendSPSocket_MP4( SP_CONNECT_HANDLE type );
void SendSPSocket( SP_CONNECT_HANDLE type );
int SPConnection(SP_CONNECT_HANDLE type);
int SP_ReceiveAck( SP_CONNECT_HANDLE type );
int SPCheckAck(unsigned char *buff);


#endif /* _DLNA_SELECTIVEPUSH_H_ */

