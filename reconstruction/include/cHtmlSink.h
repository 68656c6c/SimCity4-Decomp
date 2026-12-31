#ifndef SC4_CHTMLSINK_H
#define SC4_CHTMLSINK_H

class cHTMLElement;

class cHtmlSink
{
public:
	virtual ~cHtmlSink();
	virtual void Add(cHTMLElement *item);
};

#endif
