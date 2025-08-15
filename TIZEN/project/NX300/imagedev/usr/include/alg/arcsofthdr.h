#define ARC_HDR_OUTPUT_INDEX    1
#define ARC_HDR_IMAGE_COUNT     3

int ArcsoftHDR_Init( unsigned int workAddr, // 3MB
                     unsigned int imgwidth,   unsigned int imgheight, 
                     unsigned int src_addrY[ ARC_HDR_IMAGE_COUNT ], unsigned int src_addrC[ ARC_HDR_IMAGE_COUNT ], 
                     unsigned int src_Stride[ ARC_HDR_IMAGE_COUNT ], 
                     unsigned int dst_addrY,  unsigned int dst_addrC,  
                     unsigned int dst_Stride  );

int ArcsoftHDR_Run( void );

int ArcsoftHDR_UnInit( void );

