//#define INCLUDE_WINDOWS
#include <m_eng.h>

///////////// directory stuff
static C8 currentdir[MAX_PATH];
#define MAXDIRSTACK 40
static C8 dirstack[MAXDIRSTACK][MAX_PATH];
static S32 dirstackp;

void dirinit()
{
	testDirectories();
	//getexepath();
	//strcpy(wininfo.datadir,exepath);
	//strcat(wininfo.datadir,"\\");
	//strtolower(winmain_datadir);
	//strcat(wininfo.datadir,winmain_datadir);
//	error("wininfo.datadir is '%s'",wininfo.datadir);

//	GetCurrentDirectory(MAX_PATH,path);
//	error("path '%s'",path);
}
void direxit()
{
	if (dirstackp) {
		error("dirstack still at %d\n",dirstackp);
	} else {
		logger("dirstack empty !!!!!!!!!!!! at %d\n",dirstackp);
	}
}

U32 setdir(const C8 *s) // returns true if setdir succeeded
{
#ifdef KEEP
//	logger("setdir(%d) to '%s'\n",dirstackp,s);
	U32 r;
	C8 temp[MAX_PATH];
	if (s[0]=='\0')
		r=SetCurrentDirectory(wininfo.datadir); // no path, just use datadir
	else if (s[0]=='\\' || s[0]=='/' || s[1]==':')
		r=SetCurrentDirectory(s);	// absolute path
	else {
		strcpy(temp,wininfo.datadir);		// relative to datadir
		strcat(temp,"\\");
		strcat(temp,s);
		r=SetCurrentDirectory(temp);	// get all data from data subdirectory
	}
	GetCurrentDirectory(MAX_PATH,currentdir); 
	strtolower(currentdir);
	return r;
#else
	// TODO: try bool SDL_GetPathInfo(const char *path, SDL_PathInfo *info);
	strcpy(currentdir, s);
	return 1;
#endif
}

void pushdir()
{
//	logger("in pushandsetdir with '%s'\n",s);
	if (dirstackp>=MAXDIRSTACK)
		errorexit("pushandsetdir: dirstack too big");
	else
		strcpy(dirstack[dirstackp++],currentdir);
}

U32 pushandsetdir(const C8 *s)
{
	logger("into pushandsetdir '%s'\n", s);
	pushdir();
	return setdir(s);
}

U32 setdirdown(const C8* dn)
{
	string s = currentdir;
	s += '/';
	s += dn;
	return setdir(s.c_str());
}

U32 pushandsetdirdown(const C8* s)
{
	pushdir();
	return setdirdown(s);
}

U32 popdir()
{
	logger("into popdir\n");
	if (dirstackp<=0)
		errorexit("popdir: dirstack empty");
	return setdir(dirstack[--dirstackp]);
}

const C8* getcurdir()
{
	return currentdir;
}

void testDirectories() {
	C8* curdir = SDL_GetCurrentDirectory();
	logger("Current directory: '%s'\n", curdir);
	SDL_free(curdir);

	logger("try read only directory '%s'\n", PATH_READ);
	int count = 0;
    char **files = SDL_GlobDirectory(PATH_READ, NULL, NULL, &count);
    if (files) {
		logger("Found %d matching files\n", count);
		for (int i = 0; i < count; ++i) {
			logger("  [%d] %s\n", i, files[i]);
		}
		// Free the entire list with a single SDL_free() call
		SDL_free(files);
    }

	logger("try read only directory 'subdir' %s'\n", PATH_READ);
	count = 0;
    files = SDL_GlobDirectory((string(PATH_READ) + "/subdir").c_str(), NULL, NULL, &count);
    if (files) {
		logger("Found %d matching files\n", count);
		for (int i = 0; i < count; ++i) {
			logger("  [%d] %s\n", i, files[i]);
		}
		// Free the entire list with a single SDL_free() call
		SDL_free(files);
    }

	logger("try save directory '%s'\n", PATH_SAVE);
	count = 0;
    files = SDL_GlobDirectory(PATH_SAVE, NULL, NULL, &count);
    if (files) {
		logger("Found %d matching files\n", count);
		for (int i = 0; i < count; ++i) {
			logger("  [%d] %s\n", i, files[i]);
		}
		// Free the entire list with a single SDL_free() call
		SDL_free(files);
    }

	logger("try save directory 'a' '%s'\n", PATH_SAVE);
	count = 0;
    files = SDL_GlobDirectory((string(PATH_SAVE) + "/a").c_str(), NULL, NULL, &count);
    if (files) {
		logger("Found %d matching files\n", count);
		for (int i = 0; i < count; ++i) {
			logger("  [%d] %s\n", i, files[i]);
		}
		// Free the entire list with a single SDL_free() call
		SDL_free(files);
    }

	logger("try save directory 'config' '%s'\n", PATH_SAVE);
	count = 0;
    files = SDL_GlobDirectory((string(PATH_SAVE) + "/config").c_str(), NULL, NULL, &count);
    if (files) {
		logger("Found %d matching files\n", count);
		for (int i = 0; i < count; ++i) {
			logger("  [%d] %s\n", i, files[i]);
		}
		// Free the entire list with a single SDL_free() call
		SDL_free(files);
    }

	logger("try save directory 'foo' '%s'\n", PATH_SAVE);
	count = 0;
    files = SDL_GlobDirectory((string(PATH_SAVE) + "/foo").c_str(), NULL, NULL, &count);
    if (files) {
		logger("Found %d matching files\n", count);
		for (int i = 0; i < count; ++i) {
			logger("  [%d] %s\n", i, files[i]);
		}
		// Free the entire list with a single SDL_free() call
		SDL_free(files);
    } else {
		logger("no files found\n");
	}

// test filesystem

	bool doTestfiles = true;
	if (doTestfiles) {
		const C8* testfiles[] {
			"hi",
			"ho",
			"counter.txt",
			"subdir/subber.txt",
			"config.txt"

		};
		logger("test makeFullPath\n");
		for (const C8* testfile : testfiles) {
			const string outfile = makeFullPath(testfile);
			logger("test file = '%s', outfile = '%s'\n", testfile, outfile.c_str());
		}
		logger("test fileexist\n");
		for (const C8* testfile : testfiles) {
			bool exists = fileexist(testfile);
			logger("test file = '%s', outfile = '%d'\n", testfile, exists);
		}
		// write some subdirectories
		filesystem::create_directories(PATH_SAVE"/a/b");
		filesystem::create_directories(PATH_SAVE"/config");
		filesystem::create_directories(PATH_SAVE"/mainmenu");
		filesystem::create_directories(PATH_SAVE"/q/b");
		//if (fileexist("q/b/c.txt")) {
			FILE* fw = fopen2("q/b/c.txt", "w");
			if(fw) {
				logger("writing file\n");
				fprintf(fw, "some deep directories, two");
				fclose(fw);
			} else {
				logger("ERROR writing files\n");
			}
		//} else {
		//	logger("file doesn't exist\n");
		//}
	}
}

#ifdef KEEP
static void strtolower(C8* s)
{
	while(*s) {
		*s=tolower(*s);
		++s;
	}
}

static void strtolower(string& s)
{
	S32 i=0;
	while(s[i]) {
		s[i]=tolower(s[i]);
		++i;
	}
}

U32 setdirup()
{
	S32 len=strlen(currentdir);
	if (len<=3)
		return 0;
	S32 i;
	for (i=len-1;i>=0;--i)
		if (currentdir[i]=='/' || currentdir[i]=='\\')
			break;
	if (i>=0) {
		C8 nd[300];
		strcpy(nd,currentdir);
		if (i<=2)
			++i;
		nd[i]='\0';
		return setdir(nd);
	}
	return 0;
}

U32 pushandsetdirup()
{
	pushdir();
	return setdirup();
}

// look for space if no quotes
static C8* removequotes(C8* s)
{
	U32 i;
	if (s[0]=='\"') {
		i=1;
		while(s[i]) {
			if (s[i]=='\"') {
				s[i]='\0';
				return s+1;
			}
			++i;
		}
	}
	i=1;
	while(s[i]) {
		if (s[i]==' ' || s[i]=='\t') {
			s[i]=0;
			break;
		}
		++i;
	}
	return s;
}

static C8 exepath[MAX_PATH];
void getexepath()
{
#ifdef KEEP
// try GetCommandLine first, fails if running in a console window
// try GetCurrentDirecty next, fails if running in an IDE or drag and drop
	C8* cl=GetCommandLine();
	C8 cmdline[MAX_PATH];
	strcpy(cmdline,cl);
	C8* clp=removequotes(cmdline);
	C8 path[MAX_PATH];
	if (mgetpath(clp,path)) {
		strcpy(exepath,path);
//		error("commandline exepath '%s'",exepath);
		strtolower(exepath);
	} else {
		GetCurrentDirectory(MAX_PATH,exepath);
//		error("currentdirectory exepath '%s'",exepath);
		strtolower(exepath);
	}
#endif
}

string reldir2absdir(string rd)
{
	return string(wininfo.datadir)+"\\"+rd;
}

string absdir2reldir(string ad)
{
	strtolower(ad);
	strtolower(wininfo.datadir);
	S32 r=ad.find(wininfo.datadir);
	logger("finding '%s' in '%s' returns a %d\n",wininfo.datadir,ad.c_str(),r);
	if (r>=0) {
		S32 len=strlen(wininfo.datadir);
		if (len<(S32)ad.size()) /// skip the backslash
			++len;
//		C8 low[MAX_PATH];
		ad=ad.substr(len,ad.size()-len); 
//		strcpy(low,ad.c_str());
//		strtolower(low);
//		return low;
		return ad.c_str();
	} else
		return ad;
}

string absdir2reldirdisplay(string ad)
{
	strtolower(ad);
	strtolower(wininfo.datadir);
	S32 r=ad.find(wininfo.datadir);
	logger("findingdisplay '%s' in '%s' returns a %d\n",wininfo.datadir,ad.c_str(),r);
	if (r>=0) {
		S32 len=strlen(wininfo.datadir);
		if (len<(S32)ad.size()) /// skip the backslash
			++len;
		return string("<")+winmain_datadir+">"+ad.substr(len,ad.size()-len); 
	} else
		return ad;
}
#endif
