#ifndef SMPFSHANDLER_H
#define SMPFSHANDLER_H

#if defined(_WIN32)

#include <stdio.h>
//#include <windows.h>
#include <TCHAR.h>

#if !defined(_WIN32_WCE)
#include <io.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#endif	// _WIN32_WCE

#endif


#if defined(_LINUX)

#include "DataType.h"

#include <stdio.h>
#include <errno.h>
#include <dirent.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

typedef DIR STDDIR;

#endif


#if defined(_VXWORKS)

#if defined( _USE_TFS4_FILE_SYSTEM_)
	#include "DataType.h"
#include "tfs4_api.h"

typedef t_DIR STDDIR;
#elif defined(_USE_FMEDIA_FILE_SYSTEM_)
#include "DataType.h"
#include <fmedia_IO.h>
typedef unsigned int STDDIR;
typedef char	t_char;
#else
#include <OSAbstraction.h>

typedef char	t_char;
#endif
	

//	#ifdef _EXCAM
//		#include <FileManagement/ISDirIO.h>
		//typedef ISDirIO* STDDIR;
//	#endif
#endif

#include "SMPAString.h"

#define PTFILE_MAX_FILENAME_LEN         1024

//! Read the directory
/*!
 * \ingroup device
 *
 * SMPFSHandler class manages the directory and provides
 * the Open, Read, Close, etc. functions.
 *
 */
class SMPFSHandler
{
public:

	//! Local time structure
	struct PTTime
	{
		int year;   //!< Year (AD)
		int month;  //!< Month (1-12)
		int day;    //!< Day (1-31)
		int wday;	//!< Days since Sunday - [0,6]
		int hour;   //!< Hour (0-23)
		int minute; //!< Minute (0-59)
		int second; //!< Second (0-59)
	};

    //! Directory entry structure
    /*!
     * A consecutive call to SMPFSHandler::Read() function gets you a directory entry,
     * which may represent a file or a directory. It has several information of
     * the directory entry, such as its name, type, and size.
     */
    struct PTFile
    {
        //! Directory entry types
        enum PTEntryType
        {
            TYPE_DIR  = 0,                    //!< Directory
            TYPE_FILE = 1,                     //!< File
            TYPE_INVALID_FILE = 2                     //!< File
        };

        SMPAChar     name[PTFILE_MAX_FILENAME_LEN]; //!< The filename
        PTEntryType    type;                          //!< The file type
        unsigned long  size;                          //!< The file size
        struct PTTime  time;                          //!< The last modified time
    };

private:

    SMPAChar  m_dirname[PTFILE_MAX_FILENAME_LEN];
    void* m_id;
#if 0
#if defined(_WIN32)
	static void SetWin32Error(void);
#elif defined(_LINUX) || defined(_VXWORKS)
	static void SetLinuxError(void);
#endif
#endif

public:
    //! Create a directory
    bool CreateDir(const t_char* dirname);
    //! Delete a directory
    bool Remove(const t_char* dirname);
    //! Change the name or location of a directory
//    bool Rename(const t_char* oldname, const t_char* newname);

    SMPFSHandler() { m_dirname[0] = 0; m_id = NULL; }
    virtual ~SMPFSHandler() { /*ASSERT(FlagCreate() == false);*/ }

    //! Open a directory
    bool OpenDir(const t_char* dirname);
    //! Check if the directory is open
//    bool FlagCreate(void) { return m_dirname[0] != 0; }
    //! Close the directory
    bool CloseDir(void);

	bool Read(PTFile* file);
//	bool CloseFile( HANDLE fd) ;
	bool IsValidFile(const t_char* FullPath);
	bool IsValidFile(const t_char* FullPath, unsigned int Size);

	//add by jaekyung on April 7th, 2012... nx can handle a movie file with 2G size over, so we have to use unsigned long instead of long(string -> ulong)
	bool IsValidFile(const t_char* FullPath, unsigned long Size);
	
	bool IsDirectory(const t_char* FullPath) ;
//	static unsigned int FileSize( HANDLE pFilePath ) ;

    /** Read a directory entry.
     * @param   file(PTFile*)   [in] The highest-numbered descriptor in any of the three sets, plus 1.
     * @return  (bool) 	        true on success, otherwise false
     *                          On error, PCError is set appropriately.
     * \par Example:
     * \code
        SMPFSHandler dir;
        SMPFSHandler::PTFile fileEntry;
        int seq = 1;

        if(!dir.OpenDir(pDirPath))
        {
            cout << "To open a directory is failed. Error Num: " << PCError::Num() << endl;
            return;
        }

        while (dir.Read(&fileEntry))
        {
            cout << "Entry no. " << seq << "=================\n";
            cout << "   File name: " << fileEntry.name << endl;
            cout << "   File type: " << (fileEntry.type == PTFile::TYPE_DIR) ? "Directory" : "File" << endl;
            cout << "   File size: " << fileEntry.size << endl;
        }

        if(!dir.CloseDir(pDirPath))
        {
            cout << "To close a directory is failed. Error Num: " << PCError::Num() << endl;
            return;
        }
     * \endcode
     */
};

#endif //SMPFSHANDLER_H

