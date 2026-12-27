// flags: o2
// cRZURL_00823A90::ChangeURL: resolve newURL against an optional base URL.
// The names of the parsers come from the integrated and recorded files of their addresses, GetX/SetX from the members they touch.
#include <string>
typedef unsigned int uint32_t;
// codegen-only: novtable on both interfaces, plain form tested (two dead vtable stores remain); same declaration as 0x00821C60
class __declspec(novtable) cIGZUnknown { public: virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };

class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *s, uint32_t n);
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);
protected:
	uint32_t refCount;
};

class cRZURL_00823A90
{
public:
	enum tScheme_00823A90 { kUnknown = 0, kOther = 1, kHttp = 2, kHttps = 3, kFile = 4, kFtp = 5, kMailTo = 6, kNews = 7, kIrc = 8, kRelative = 9 };
	cRZURL_00823A90(const cRZString &url_00823A90) : mAllowRelative_00823A90(true), mParsed_00823A90(false), mSchemeType_00823A90(kUnknown), mURL(url_00823A90), mPort(0) {}	// 0x00821C60
	~cRZURL_00823A90();
	// 0x008231B0 and the parsers it calls had visible bodies here: ChangeURL knows that its strings are not kept
	bool Parse(cRZString &url_00823A90)
	{
		bool parsed = false;
		mSchemeType_00823A90 = kUnknown;
		mScheme.erase(); mUsername.erase(); mPassword.erase(); mHost.erase(); mPath.erase(); mParams.erase(); mQuery.erase(); mFragment.erase();
		mPort = 0;
		ParseScheme_00823A90(url_00823A90);
		if (mSchemeType_00823A90 == kHttp || mSchemeType_00823A90 == kHttps) { ParseUsernameAndPassword_00823A90(url_00823A90); ParseServerAndPort_00823A90(url_00823A90); parsed = ParseURLHTTP_00823A90(url_00823A90); }
		else if (mSchemeType_00823A90 == kFile) { ParseServerAndPort_00823A90(url_00823A90); parsed = ParseURLFile_00823A90(url_00823A90); }
		else if (mSchemeType_00823A90 == kFtp) { ParseUsernameAndPassword_00823A90(url_00823A90); ParseServerAndPort_00823A90(url_00823A90); parsed = ParseURLFTP_00823A90(url_00823A90); }
		else if (mSchemeType_00823A90 == kMailTo) parsed = ParseURLMailTo_00823A90(url_00823A90);
		else if (mSchemeType_00823A90 == kNews) parsed = ParseURLNews_00823A90(url_00823A90);
		else if (mSchemeType_00823A90 == kIrc) { ParseUsernameAndPassword_00823A90(url_00823A90); ParseServerAndPort_00823A90(url_00823A90); parsed = ParseURLHTTP_00823A90(url_00823A90); }
		else if (mSchemeType_00823A90 == kRelative) { ParseServerAndPort_00823A90(url_00823A90); parsed = ParseURLHTTP_00823A90(url_00823A90); }
		else if (mSchemeType_00823A90 == kOther) parsed = ParseURLOther_00823A90(url_00823A90);
		mParsed_00823A90 = parsed;
		return parsed;
	}
	bool ParseScheme_00823A90(cRZString &url_00823A90)	// 0x00822180
	{
		mSchemeType_00823A90 = kUnknown;
		mScheme.erase();
		if (url_00823A90.find("URL:") == 0 || url_00823A90.find("url:") == 0)
			url_00823A90.erase(0, 4);
		if (url_00823A90.find("mailto:") == 0)
		{
			mScheme.assign(url_00823A90.c_str(), 6);
			url_00823A90.erase(0, 7);
			return true;
		}

		unsigned int separator = url_00823A90.find("://");
		if (separator < url_00823A90.size())
		{
			for (unsigned int i = 0; i < separator; ++i)
				mScheme += (char)tolower(url_00823A90[i]);
			url_00823A90.erase(0, separator + 1);
		}

		if (mScheme.size())
		{
			if (mScheme.find("http") == 0)
				mSchemeType_00823A90 = kHttp;
			else if (mScheme.find("https") == 0)
				mSchemeType_00823A90 = kHttps;
			else if (mScheme.find("file") == 0)
				mSchemeType_00823A90 = kFile;
			else if (mScheme.find("ftp") == 0)
				mSchemeType_00823A90 = kFtp;
			else if (mScheme.find("mailto") == 0)
				mSchemeType_00823A90 = kMailTo;
			else if (mScheme.find("news") == 0)
				mSchemeType_00823A90 = kNews;
			else if (mScheme.find("nntp") == 0)
				mSchemeType_00823A90 = kNews;
			else if (mScheme.find("irc") == 0)
				mSchemeType_00823A90 = kIrc;
		}

		if (mSchemeType_00823A90 == kUnknown)
		{
			if (!mAllowRelative_00823A90)
			{
				if (url_00823A90.find("www.") == 0)
					mSchemeType_00823A90 = kHttp;
				else if (url_00823A90.find("ftp.") == 0)
					mSchemeType_00823A90 = kFtp;
				else if (url_00823A90.find("news.") == 0)
					mSchemeType_00823A90 = kNews;
				else if (url_00823A90.find("nntp.") == 0)
					mSchemeType_00823A90 = kNews;
				else if (url_00823A90.find("irc.") == 0)
					mSchemeType_00823A90 = kIrc;
				url_00823A90.insert(0, "//");
				return true;
			}

			mSchemeType_00823A90 = kRelative;
			unsigned int colon = url_00823A90.find(':');
			if (colon < url_00823A90.size() && colon >= 1)
			{
				unsigned int i;
				for (i = colon - 1; i != std::string::npos; --i)
				{
					if (!isalnum(url_00823A90[i]) && url_00823A90[i] != '+' && url_00823A90[i] != '.' && url_00823A90[i] != '-')
						break;
				}
				if (i == std::string::npos)
				{
					mSchemeType_00823A90 = kOther;
					mScheme.assign(url_00823A90.c_str(), colon);
					url_00823A90.erase(0, colon + 1);
				}
			}
		}
		return true;
	}
	bool ParseUsernameAndPassword_00823A90(cRZString &url_00823A90)	// 0x008226D0
	{
		mUsername.erase();
		mPassword.erase();
		if (url_00823A90.find("//") == 0)
		{
			cRZString::size_type at = url_00823A90.find('@', 0);
			if (at < url_00823A90.size())
			{
				mUsername.assign(url_00823A90.c_str(), at);
				url_00823A90.erase(0, at + 1);
				cRZString::size_type colon = mUsername.find(':', 0);
				if (colon < mUsername.size())
				{
					mPassword.assign(mUsername.c_str() + colon + 1, mUsername.size() - colon - 1);
					mUsername.erase(colon, mUsername.size() - colon);
				}
			}
		}
		return true;
	}
	bool ParseServerAndPort_00823A90(cRZString &url_00823A90)	// 0x008227E0, not byte-verified here
	{
		mHost.erase();
		mPort = 0;
		if (url_00823A90.find("//") != 0)
			return true;
		url_00823A90.erase(0, 2);
		cRZString::size_type length = url_00823A90.size();
		if (mSchemeType_00823A90 == kFile)
			return true;
		cRZString::size_type colon = url_00823A90.find(':');
		cRZString::size_type slash = url_00823A90.find('/');
		if (colon <= slash && colon < length)
		{
			char digits[16];
			cRZString::size_type count = 0;
			for (cRZString::size_type i = colon + 1; i < length && isdigit(url_00823A90[i]); ++i)
			{
				if (count < 15)
					digits[i - (colon + 1)] = url_00823A90[i];
				++count;
			}
			digits[count] = 0;
			if (digits[0])
				mPort = atol(digits);
			mHost.assign(url_00823A90.begin(), url_00823A90.begin() + colon);
			url_00823A90.erase(0, colon + count + 1);
			return true;
		}
		if (slash < length)
		{
			mHost.assign(url_00823A90.begin(), url_00823A90.begin() + slash);
			url_00823A90.erase(0, slash);
			return true;
		}
		if (mSchemeType_00823A90 == kHttp || mSchemeType_00823A90 == kHttps)
		{
			cRZString::size_type end = url_00823A90.find(';');
			if (end < url_00823A90.size())
			{
				mHost.assign(url_00823A90.c_str(), end);
				url_00823A90.erase(0, end);
			}
			if (mHost.size() == 0)
			{
				end = url_00823A90.find('?');
				if (end < url_00823A90.size())
				{
					mHost.assign(url_00823A90.c_str(), end);
					url_00823A90.erase(0, end);
				}
			}
			if (mHost.size() == 0)
			{
				end = url_00823A90.find('#');
				if (end < url_00823A90.size())
				{
					mHost.assign(url_00823A90.c_str(), end);
					url_00823A90.erase(0, end);
				}
			}
		}
		if (mHost.size() == 0)
		{
			mHost = url_00823A90;
			url_00823A90.erase();
		}
		return true;
	}
	bool ParseURLHTTP_00823A90(cRZString &url_00823A90)	// 0x00822A10, not byte-verified here
	{
		mPath.erase();
		mParams.erase();
		mQuery.erase();
		mFragment.erase();
		if (url_00823A90.size() != 0)
		{
			cRZString::size_type params = url_00823A90.find(';');
			cRZString::size_type query = url_00823A90.find('?');
			cRZString::size_type fragment = url_00823A90.find('#');
			if (params < url_00823A90.size() && params < query && params < fragment)
			{
				cRZString::size_type end = query < url_00823A90.size() ? query : fragment < url_00823A90.size() ? fragment : url_00823A90.size();
				if (mPath.size() == 0)
					mPath.assign(url_00823A90.c_str(), params);
				mParams.assign(url_00823A90.c_str() + params, end - params);
				url_00823A90.erase(0, end);
			}
			query = url_00823A90.find('?');
			fragment = url_00823A90.find('#');
			if (query < url_00823A90.size() && query < fragment)
			{
				cRZString::size_type end = fragment < url_00823A90.size() ? fragment : url_00823A90.size();
				if (mPath.size() == 0)
					mPath.assign(url_00823A90.c_str(), query);
				mQuery.assign(url_00823A90.c_str() + query, end - query);
				url_00823A90.erase(0, end);
			}
			fragment = url_00823A90.find('#');
			if (fragment < url_00823A90.size())
			{
				if (mPath.size() == 0)
					mPath.assign(url_00823A90.c_str(), fragment);
				mFragment.assign(url_00823A90.c_str() + fragment, url_00823A90.size() - fragment);
				url_00823A90.erase();
			}
			if (mPath.size() == 0)
				mPath = url_00823A90;
		}
		else if (mSchemeType_00823A90 != 9)
			mPath = "/";
		url_00823A90.erase();
		return true;
	}
	bool ParseURLFile_00823A90(cRZString &url_00823A90)	// 0x00822D50
	{
		if (mHost == "localhost")
			mHost.erase();
		mParams.erase();
		mQuery.erase();
		mFragment.erase();
		mPath = url_00823A90;
		url_00823A90.erase();
		return true;
	}
	bool ParseURLFTP_00823A90(cRZString &url_00823A90)	// 0x00822DF0, not byte-verified here
	{
		mPath.erase();
		mParams.erase();
		mQuery.erase();
		mFragment.erase();
		if (url_00823A90.size() == 0)
			url_00823A90 = "/";
		else
		{
			cRZString::size_type params = url_00823A90.find(';');
			if (params < url_00823A90.size())
			{
				mPath.assign(url_00823A90.c_str(), params);
				mParams.assign(url_00823A90.c_str() + params, url_00823A90.size() - params);
			}
			else
				mPath = url_00823A90;
		}
		url_00823A90.erase();
		return true;
	}
	bool ParseURLMailTo_00823A90(cRZString &url_00823A90)	// 0x00822F30, not byte-verified here
	{
		mPath.erase();
		mParams.erase();
		mQuery.erase();
		mFragment.erase();
		mPath = url_00823A90;
		url_00823A90.erase();
		return mPath.size() != 0;
	}
	bool ParseURLNews_00823A90(cRZString &url_00823A90)	// 0x00822F30, not byte-verified here
	{
		mPath.erase();
		mParams.erase();
		mQuery.erase();
		mFragment.erase();
		mPath = url_00823A90;
		url_00823A90.erase();
		return mPath.size() != 0;
	}
	bool ParseURLOther_00823A90(cRZString &url_00823A90)	// 0x00822FC0
	{
		mPath = url_00823A90;
		url_00823A90.erase();
		return true;
	}
	bool MakeURLStringFromComponents();
	const cRZString &GetScheme();
	const cRZString &GetUsername();
	const cRZString &GetPassword();
	const cRZString &GetHost();
	const cRZString &GetPath();
	const cRZString &GetParams();
	const cRZString &GetQuery();
	const cRZString &GetFragment();
	void SetScheme(const cRZString &scheme);
	void SetUsername(const cRZString &username);
	void SetPassword(const cRZString &password);
	void SetHost(const cRZString &host);
	void SetPath(const cRZString &path);
	void SetParams(const cRZString &params);
	void SetQuery(const cRZString &query);
	void SetFragment(const cRZString &fragment);
	cRZURL_00823A90 &operator=(const cRZURL_00823A90 &other);
	bool ChangeURL(const cRZString &newURL, const cRZString *baseURL);
private:
	bool mAllowRelative_00823A90;	// 0x00
	bool mParsed_00823A90;	// 0x01
	int mSchemeType_00823A90;	// 0x04
	cRZString mURL;	// 0x08
	cRZString mScheme;	// 0x1c
	cRZString mUsername;	// 0x30
	cRZString mPassword;	// 0x44
	cRZString mHost;	// 0x58
	cRZString mPath;	// 0x6c
	cRZString mParams;	// 0x80
	cRZString mQuery;	// 0x94
	cRZString mFragment;	// 0xa8
	int mPort;	// 0xbc
};

void __cdecl NormalizePath_00821890_00823A90(cRZString *path);

#pragma code_seg(".text$00823A90")
bool cRZURL_00823A90::ChangeURL(const cRZString &newURL, const cRZString *baseURL)
{
	mParsed_00823A90 = false;
	mSchemeType_00823A90 = kUnknown;
	mPort = 0;
	mURL.erase();
	mScheme.erase();
	mPassword.erase();
	mHost.erase();
	mPath.erase();
	if (!baseURL || baseURL->size() == 0)
	{
		cRZString urlString_00823A90(newURL);
		mURL = newURL;
		return Parse(urlString_00823A90);
	}
	if (newURL.size() == 0)
	{
		mURL = *baseURL;
		return true;
	}

	cRZString urlString_00823A90(newURL);
	cRZURL_00823A90 url_00823A90(urlString_00823A90);
	url_00823A90.Parse(urlString_00823A90);
	// codegen-only: base class assignment, as in the integrated cRZURL_00823A90::operator= (0x00821E20). The plain "url.mURL = cRZString()" calls
	// cRZString::operator= (0.096); the original expands the assignment here and calls that operator everywhere else.
	url_00823A90.mURL.std::string::operator=(cRZString());
	cRZString baseString_00823A90(*baseURL);
	cRZURL_00823A90 base(baseString_00823A90);
	base.Parse(baseString_00823A90);
	if (url_00823A90.GetScheme().size() != 0)
	{
		mURL = newURL;
	}
	else
	{
		// Take every missing part from the base URL.
		url_00823A90.SetScheme(base.GetScheme());
		if (url_00823A90.GetUsername().size() == 0)
			url_00823A90.SetUsername(base.GetUsername());
		if (url_00823A90.GetPassword().size() == 0)
			url_00823A90.SetPassword(base.GetPassword());
		if (url_00823A90.GetHost().size() == 0)
			url_00823A90.SetHost(base.GetHost());
		if (url_00823A90.mPort == 0)
			url_00823A90.mPort = base.mPort;
		const cRZString &urlPath = url_00823A90.GetPath();
		if (urlPath.size() >= 1)
		{
			if (urlPath[0] != '/')
			{
				// Relative path: replace the last component of the base path.
				cRZString path(base.GetPath());
				cRZString::size_type slash = path.rfind('/');
				if (slash < path.size())
					path.erase(slash + 1, path.size() - slash - 1);
				path.append(url_00823A90.GetPath());
				NormalizePath_00821890_00823A90(&path);
				url_00823A90.SetPath(path);
			}
		}
		else
		{
			url_00823A90.SetPath(base.GetPath());
			if (url_00823A90.GetParams().size() == 0)
			{
				url_00823A90.SetParams(base.GetParams());
				if (url_00823A90.GetQuery().size() == 0)
				{
					url_00823A90.SetQuery(base.GetQuery());
					if (url_00823A90.GetFragment().size() == 0)
						url_00823A90.SetFragment(base.GetFragment());
				}
			}
		}
		url_00823A90.MakeURLStringFromComponents();
		*this = url_00823A90;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
