#if defined(HANDLE_FS_NOTIFY)

/*********************************************************************
@file FileSystemMonitor.h
@author		: Hochul Shin
@date	: Wed, 5, Nov 2008  
*********************************************************************/

#ifndef FileSystemMonitor_H 

#define FileSystemMonitor_H 


#include <TCHAR.h>


class FileSystemMonitor  {

public :
	static FileSystemMonitor* GetInstance();

	void DestroyInstance();

	////    Constructors and destructors    ////
private :

	//## auto_generated 
	FileSystemMonitor();

	//## auto_generated 
	~FileSystemMonitor();


	////    Operations    ////
public :

	//## operation ChangeHandler() 
	static void ChangeHandler(const TCHAR* path);

	//## operation CreateHandler() 
	static void CreateHandler(const TCHAR* path);

	//## operation DeleteHandler() 
	static void DeleteHandler(const TCHAR* path);

	//## operation RenameHandler() 
	static void RenameHandler(const TCHAR* oldpath, const TCHAR* newpath);


	////    Additional operations    ////
public :

	void RegisterDirectory(const TCHAR *DirPath);

private :
	
	static FileSystemMonitor *singleInstance;

};
#endif  

#endif  // HANDLE_FS_NOTIFY

