#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define MEM_SIZE 64

int main(int argc, char *argv[])
{
	switch(argc)
	{
		case 1:
		{
			printf("%s: missed operand, source file needed\n", argv[0]);
			break;
		}
		case 2:
		{
			printf("%s: missed operand after \"%s\", destination file needed\n", argv[0], argv[1]);
			break;
		}
	
	}
	char buf[MEM_SIZE];
	int n;
	int sourcefd;
	int destfd;
	int dirfd;
	struct stat tmpstat;
	
	

	if(argc==3)
	{
		stat(argv[1], &tmpstat);
		sourcefd=open(argv[1], O_RDONLY, 0);
		destfd=creat(argv[2], tmpstat.st_mode);
		
		// single file copy
		while((n=read(sourcefd, buf, MEM_SIZE))>0)
		{
			write(destfd, buf, n);
		}
	}
	else
	{
		//multiply file copy
		for(int i=1;i<argc-1;i++)
		{
			sourcefd=open(argv[i], O_RDONLY, 0);
			dirfd=open(argv[argc-1], O_RDONLY, 0);
			stat(argv[1], &tmpstat);
			destfd=openat(dirfd, argv[i], O_CREAT|O_WRONLY|O_TRUNC, tmpstat.st_mode);

			while((n=read(sourcefd, buf, MEM_SIZE))>0)
			{
				write(destfd, buf, n);
			}
		}
	}
 
	return 0;
}
