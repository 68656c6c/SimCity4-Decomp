#ifndef SC4_CHTMLIMAGEREQUESTER_H
#define SC4_CHTMLIMAGEREQUESTER_H
// cHTMLImageRequester: what cHTMLDocument::RequestImage (0x009059FC) tells when an image is there. Second base of cHTMLBODY (+0x28) and a
// base of cHTMLIMG (+0x20). The name is that of the Mac build (hierarchy); vtable 0x00ACE158, one slot. The name of the slot is ours.
class cIGZBuffer;

class cHTMLImageRequester
{
public:
	virtual bool SetImage(cIGZBuffer *image) = 0;   // true: the document must be laid out again (0x009059FC)
};

#endif
