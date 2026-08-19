typedef unsigned char *POINTER;
typedef unsigned short UINT2;
typedef unsigned int UINT4;

typedef struct
{
    UINT4           state[4];
    UINT4           count[2];
    unsigned char   buffer[64];
} MD5_CTX;

void MD5Init (MD5_CTX *context);
void MD5Update (MD5_CTX *context, unsigned char *input, unsigned int inputLen);
void MD5Final (unsigned char digest[16], MD5_CTX *context);
void MD5Print (unsigned char digest[16], char *outbuf);
void MD5Digest (unsigned char *input, unsigned int inputLen, char *outbuf);
