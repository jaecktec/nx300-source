#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <sys/ioctl.h>

#include <exfat_ioctl.h>

#define  MAX_BUF_SIZE     (200 * 1024)

char ibuf[MAX_BUF_SIZE] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
char obuf[4];

unsigned int BUF_SIZE;
unsigned int cluster_size;

void exfat_mmop_combine_test()
{
    int i, n, fd1, fd2, ret, off;
    int size1 = BUF_SIZE;   /* 0, cluster_size, BUF_SIZE */
    int size2 = BUF_SIZE-4; /* 0, BUF_SIZE-4 */
    EXFAT_MMOP_PARA_COMBINE_T para;

#if 1
    /* create the target file */
    fd1 = creat("/mnt/mmc/tar_file1", 0666);
    if (fd1 < 0) {
        printf("exfat_mmop_combine_test: target file creation error.\n");
        return;
    }

    /* create a file to be added */
    fd2 = creat("/mnt/mmc/old_file1", 0666);
    if (fd2 < 0) {
        printf("exfat_mmop_combine_test: old file creation error.\n");
        return;
    }

    write(fd1, ibuf+0, size1);
    write(fd2, ibuf+4, size2);

    close(fd1);
    close(fd2);

    /* verify data before ioctl*/
    fd1 = open("/mnt/mmc/tar_file1", O_RDWR, 0);
    if (fd1 < 0) {
        printf("exfat_mmop_combine_test: target file open error.\n");
        return;
    }

    fd2 = open("/mnt/mmc/old_file1", 0666);
    if (fd2 < 0) {
        printf("exfat_mmop_combine_test: old file open error.\n");
        return;
    }

    n = read(fd1, obuf, 4);
    printf("exfat_mmop_combine_test: (off=0, n=%d) ", n);
    for (i = 0; i < n; i++) printf("%c ", obuf[i]);
    printf("\n");

    n = read(fd2, obuf, 4);
    printf("exfat_mmop_combine_test: (off=0, n=%d) ", n);
    for (i = 0; i < n; i++) printf("%c ", obuf[i]);
    printf("\n\n");

    close(fd1);        
    close(fd2);
#endif

#if 1
    /* do ioctl */
    fd1 = open("/mnt/mmc/tar_file1", O_RDWR, 0);
    if (fd1 < 0) {
        printf("exfat_mmop_cobine_test: target file open error.\n");
        return;
    }
    
    para.PathAdd = "/mnt/mmc/old_file1";
   
    ret = ioctl(fd1, EXFAT_MMOP_CMD_COMBINE, &para);
    if (ret < 0) {
        printf("exfat_mmop_combine_test: ioctl failed(%d).\n", ret);
    }

    close(fd1);
  
    /* verify data after ioctl*/
    fd1 = open("/mnt/mmc/tar_file1", O_RDWR, 0);
    if (fd1 < 0) {
        printf("exfat_mmop_combine_test: target file open error.\n");
        return;
    }

    n = read(fd1, obuf, 4);
    printf("exfat_mmop_combine_test: (off=0 n=%d) ", n);
    for (i = 0; i < n; i++) printf("%c ", obuf[i]);
    printf("\n");

    off = (size1 + (cluster_size - 1)) & ~(cluster_size - 1);
    
    if (lseek(fd1, off, 0) >= 0) {
        n = read(fd1, obuf, 4);
        printf("exfat_mmop_combine_test: (off=%d, n=%d) ", off, n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }

    close(fd1);
    
    fd2 = open("/mnt/mmc/old_file1", O_RDWR, 0);
    if (fd2 < 0) {
        printf("exfat_mmop_combine_test: old file open error(OK).\n");
        return;
    }
    else {
        printf("exfat_mmop_combine_test: old file opened(OOPS).\n");
        close(fd2);
    }
#endif
}

void exfat_mmop_divide_test()
{
    int i, n, fd, ret, off;
    int offset = BUF_SIZE; /* 0, cluster_size, BUF_SIZE >> 1, BUF_SIZE */
    EXFAT_MMOP_PARA_DIVIDE_T para;

#if 1
    /* create the target file */    
    fd = creat("/mnt/mmc/tar_file2", 0666);
    if (fd < 0) {
        printf("exfat_mmop_divide_test: target file creation error.\n");
        return;
    }

    write(fd, ibuf, BUF_SIZE);

    lseek(fd, offset, 0);
    write(fd, ibuf+4, BUF_SIZE-4-offset);

    close(fd);

    /* verify data before ioctl */
    fd = open("/mnt/mmc/tar_file2", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_divide_test: target file open error.\n");
        return;
    }

    n = read(fd, obuf, 4);
    printf("exfat_mmop_divide_test: (off=0, n=%d) ", n);
    for (i = 0; i < n; i++) printf("%c ", obuf[i]);
    printf("\n");

    if (lseek(fd, offset, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_divide_test: (off=%d, n=%d) ", offset, n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n\n");
    }
    
    close(fd);
#endif

#if 1
    /* do ioctl */
    fd = open("/mnt/mmc/tar_file2", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_divide_test: target file open error.\n");
        return;
    }
    
    para.PathNew = "/mnt/mmc/new_file2";
    para.Offset = offset;
   
    ret = ioctl(fd, EXFAT_MMOP_CMD_DIVIDE, &para);
    if (ret < 0) {
        printf("exfat_mmop_divide_test: ioctl failed(%d).\n", ret);
    }

    close(fd);
    
    /* verify data after ioctl */
    fd = open("/mnt/mmc/new_file2", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_divide_test: new file open error.\n");
        return;
    }

    off = offset - (offset & ~(cluster_size - 1));
    
    if (lseek(fd, off, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_divide_test: (off=%d, n=%d) ", off, n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }
    
    close(fd);
#endif
}

void exfat_mmop_insert_cluster_test()
{
    int i, n, fd, ret;
    EXFAT_MMOP_PARA_INSCLU_T para;

#if 1
    /* create the target file */    
    fd = creat("/mnt/mmc/tar_file3", 0666);
    if (fd < 0) {
        printf("exfat_mmop_insclu_test: target file creation error.\n");
        return;
    }

    /* write data */
    write(fd, ibuf, BUF_SIZE);
    
    lseek(fd, cluster_size*2, 0);
    write(fd, ibuf+4, 4);

    lseek(fd, cluster_size*4, 0);
    write(fd, ibuf+8, 4);

    close(fd);

    /* verify data before ioctl */
    fd = open("/mnt/mmc/tar_file3", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_insclu_test: target file open error.\n");
        return;
    }

    n = read(fd, obuf, 4);
    printf("exfat_mmop_insclu_test: (off=0, n=%d) ", n);
    for (i = 0; i < n; i++) printf("%c ", obuf[i]);
    printf("\n");

    if (lseek(fd, cluster_size*2, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_insclu_test: (off=clu*2, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }

    if (lseek(fd, cluster_size*4, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_insclu_test: (off=clu*4, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n\n");
    }

    close(fd);
#endif

#if 1    
    /* do ioctl - insert clusters */
    fd = open("/mnt/mmc/tar_file3", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_insclu_test: target file open error.\n");
        return;
    }

    para.ClusterOffset = 7; /* 0, 2, 7 */
    para.ClusterCnt = 2;    /* 0, 2 */
    para.Data = ibuf+12;    /* NULL, ibuf+12 */

    ret = ioctl(fd, EXFAT_MMOP_CMD_INSCLU, &para);
    if (ret < 0) {
        printf("exfat_mmop_insclu_test: ioctl failed(%d).\n", ret);
    }
    if (para.ClusterCntInserted != para.ClusterCnt) {
        printf("exfat_mmop_insclu_test: ClusterCntInserted=%u\n", para.ClusterCntInserted); 
    }

    close(fd);

    /* verify data after ioctl */
    fd = open("/mnt/mmc/tar_file3", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_insclu_test: target file open error.\n");
        return;
    }

    n = read(fd, obuf, 4);
    printf("exfat_mmop_insclu_test: (off=0, n=%d) ", n);
    for (i = 0; i < n; i++) printf("%c ", obuf[i]);
    printf("\n");

    if (lseek(fd, cluster_size*2, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_insclu_test: (off=clu*2, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }
    
    if (lseek(fd, cluster_size*4, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_insclu_test: (off=clu*4, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }

    if (lseek(fd, cluster_size*7, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_insclu_test: (off=clu*7, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }

    close(fd);
#endif
}

void exfat_mmop_delete_cluster_test()
{
    int i, n, fd, ret;
    EXFAT_MMOP_PARA_DELCLU_T para;

#if 1
    /* create the target file */    
    fd = creat("/mnt/mmc/tar_file4", 0666);
    if (fd < 0) {
        printf("exfat_mmop_delclu_test: target file creation error.\n");
        return;
    }

    /* write data */
    write(fd, ibuf, BUF_SIZE);
    
    lseek(fd, cluster_size*2, 0);
    write(fd, ibuf+8, 4);

    lseek(fd, cluster_size*4, 0);
    write(fd, ibuf+4, 4);

    lseek(fd, cluster_size*6, 0);
    write(fd, ibuf+12, 4);

    close(fd);

    /* verify data before ioctl */
    fd = open("/mnt/mmc/tar_file4", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_delclu_test: target file open error.\n");
        return;
    }

    n = read(fd, obuf, 4);
    printf("exfat_mmop_delclu_test: (off=0, n=%d) ", n);
    for (i = 0; i < n; i++) printf("%c ", obuf[i]);
    printf("\n");

    if (lseek(fd, cluster_size*2, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_delclu_test: (off=clu*2, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }

    if (lseek(fd, cluster_size*4, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_delclu_test: (off=clu*4, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }

    if (lseek(fd, cluster_size*6, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_delclu_test: (off=clu*6, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n\n");
    }
    
    close(fd);
#endif

#if 1
    /* do ioctl - delete clusters */
    fd = open("/mnt/mmc/tar_file4", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_delclu_test: target file open error.\n");
        return;
    }

    para.ClusterOffset = 7; /* 0, 2, 7 */
    para.ClusterCnt = 2;    /* 0, 2, 7 */ 
    
    ret = ioctl(fd, EXFAT_MMOP_CMD_DELCLU, &para);
    if (ret < 0) {
        printf("exfat_mmop_delclu_test: ioctl failed(%d).\n", ret);
    }
    if (para.ClusterCntDeleted != para.ClusterCnt) {
        printf("exfat_mmop_delclu_test: ClusterCntDeleted=%u\n", para.ClusterCntDeleted); 
    }

    close(fd);

    /* verify data after ioctl */
    fd = open("/mnt/mmc/tar_file4", O_RDWR, 0);
    if (fd < 0) {
        printf("exfat_mmop_delclu_test: target file open error.\n");
        return;
    }

    n = read(fd, obuf, 4);
    printf("exfat_mmop_delclu_test: (off=0, n=%d) ", n);
    for (i = 0; i < n; i++) printf("%c ", obuf[i]);
    printf("\n");

    if (lseek(fd, cluster_size*2, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_delclu_test: (off=clu*2, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }
    
    if (lseek(fd, cluster_size*4, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_delclu_test: (off=clu*4, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n");
    }

    if (lseek(fd, cluster_size*6, 0) >= 0) {
        n = read(fd, obuf, 4);
        printf("exfat_mmop_delclu_test: (off=clu*6, n=%d) ", n);
        for (i = 0; i < n; i++) printf("%c ", obuf[i]);
        printf("\n\n");
    }

    close(fd);
#endif
}

int main() 
{
    int fd, ret;
    
    fd = open("/mnt/mmc", O_RDONLY, 0);
    if (fd < 0) {
        printf("main: dir open error.\n");
        return 0;
    }
    ret = ioctl(fd, EXFAT_CMD_GET_CLU_SIZE, &cluster_size);
    if (ret < 0) {
        printf("main: ioctl failed(%d).\n", ret);
    }
    
    close(fd);

    if (!ret) {
        printf("cluster_size = %u\n", cluster_size);
        
        if (cluster_size == 16384)
            BUF_SIZE = 100 * 1024;
        else
            BUF_SIZE = 200 * 1024;
            
        exfat_mmop_combine_test();
        exfat_mmop_divide_test();
        exfat_mmop_insert_cluster_test();
        exfat_mmop_delete_cluster_test();
    }
    
    return 0;
}