#ifndef SC4_CRZURL_H
#define SC4_CRZURL_H

// cRZURL (0xc0 bytes): a URL and its parts. The parts are filled the first time one is asked for.
// Method names from the pairings with the Mac builds (names/mac64_pairs.tsv, work/gx/winmac.tsv) unless marked "our name";
// the names of the fields and of the schemes are ours.
#include <new>
#include "cRZString.h"

class cRZURL
{
public:
	enum tScheme { kUnknown = 0, kOther = 1, kHttp = 2, kHttps = 3, kFile = 4, kFtp = 5, kMailTo = 6, kNews = 7, kIrc = 8, kRelative = 9 };

	cRZURL();                               // 0x008216E0
	cRZURL(const cRZString &url);           // 0x00821C60
	~cRZURL();                              // 0x008128A0
	cRZURL &operator=(const cRZURL &src);   // 0x00821E20

	bool ChangeURL(const cRZString &url, const cRZString *base);   // 0x00823A90
	bool ChangeURL(const cRZString &url, cRZURL *base);            // 0x00823ED0

	void SetFullURL(const cRZString &url, bool parseAgain);   // 0x00821FC0
	void SetScheme(const cRZString &scheme);                  // 0x00822000, our name
	void SetUsername(const cRZString &username);              // 0x00822030, our name
	void SetPassword(const cRZString &password);              // 0x00822060, our name
	void SetServer(const cRZString &server);                  // 0x00822090, our name
	void SetAbsolutePath(const cRZString &path);              // 0x008220C0, our name
	void SetParameters(const cRZString &parameters);          // 0x008220F0, our name
	void SetQuery(const cRZString &query);                    // 0x00822120, our name
	void SetFragment(const cRZString &fragment);              // 0x00822150, our name

	const cRZString &GetFullURL() const;      // 0x008216C0
	int GetPort() const;                      // 0x008216D0
	int GetURLType();                         // 0x008236A0
	const cRZString &GetScheme();             // 0x00823710, our name
	const cRZString &GetUsername();           // 0x00823780, our name
	const cRZString &GetPassword();           // 0x008237F0, our name
	const cRZString &GetServer();             // 0x00823860
	const cRZString &GetAbsolutePath();       // 0x008238D0
	const cRZString &GetParameters();         // 0x00823940
	const cRZString &GetQuery();              // 0x008239B0
	const cRZString &GetFragment();           // 0x00823A20
	bool IsURLRelative();                     // 0x008235F0
	static bool IsURLRelative(const cRZString &url);   // 0x00823660

	bool MakeURLStringFromComponents();       // 0x008233D0

private:
	// Parses a copy of mURL (our name). The original's copy is an ordinary local: cl leaves out the vtable store of its destructor because it
	// has seen the body of ParseURL and knows that the string is not kept. That body is in another source here, so only the string is destroyed.
	__forceinline void ParseFullURL()
	{
		char room[sizeof(cRZString)];
		cRZString *url = new (room) cRZString(mURL);
		ParseURL(*url);
		static_cast<std::string *>(url)->~basic_string();
	}

	// Each parser takes its part off the front of the string.
	bool ParseURL(cRZString &url);                   // 0x008231B0
	bool ParseScheme(cRZString &url);                // 0x00822180
	bool ParseUsernameAndPassword(cRZString &url);   // 0x008226D0
	bool ParseServerAndPort(cRZString &url);         // 0x008227E0
	bool ParseURLHTTP(cRZString &url);               // 0x00822A10
	bool ParseURLFILE(cRZString &url);               // 0x00822D50
	bool ParseURLFTP(cRZString &url);                // 0x00822DF0
	bool ParseURLNews(cRZString &url);               // 0x00822F30, our name
	bool ParseURLMailTo(cRZString &url);             // 0x00822F30, our name; the two have one body, which the linker folded
	bool ParseURLUnknown(cRZString &url);            // 0x00822FC0

	bool mAllowRelative;
	bool mParsed;           // +0x01
	int mSchemeType;        // +0x04
	cRZString mURL;         // +0x08
	cRZString mScheme;      // +0x1c
	cRZString mUsername;    // +0x30
	cRZString mPassword;    // +0x44
	cRZString mHost;        // +0x58
	cRZString mPath;        // +0x6c
	cRZString mParams;      // +0x80
	cRZString mQuery;       // +0x94
	cRZString mFragment;    // +0xa8
	int mPort;              // +0xbc
};

typedef char cRZURL_has_0xc0_bytes[sizeof(cRZURL) == 0xc0 ? 1 : -1];

#endif
