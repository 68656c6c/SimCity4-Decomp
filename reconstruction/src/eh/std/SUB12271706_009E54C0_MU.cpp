// flags: eh
// std::_Locale_impl::make_classic_locale: constructs the classic "C" locale and its facets for char and
// wchar_t in static storage. (STLport 4.5.3/4.6.0, src/locale_impl.cpp.)
#include <string>
#include <stl/_locale.h>
#include <stl/_ctype.h>
#include <stl/_codecvt.h>
#include <stl/_collate.h>
#include <stl/_numpunct.h>
#include <stl/_num_get.h>
#include <stl/_num_put.h>
#include <stl/_time_facets.h>
#include <stl/_monetary.h>
#include <stl/_messages_facets.h>
#include <stl/_istream.h>

// std::string whose constructor is the copy at 0x00408000. It needs a name of its own because the project
// already binds std::string's constructor to another copy, 0x00934104.
struct LibraryString_009E54C0 : std::string
{
    LibraryString_009E54C0(const char* text, const std::allocator<char>& alloc = std::allocator<char>());
};

_STLP_BEGIN_NAMESPACE

// (the library's private class, src/locale_impl.h)
class _Locale_impl
{
public:
    _Locale_impl(const char* s);
    virtual ~_Locale_impl();
    virtual void incr_009E54C0();
    virtual void decr_009E54C0();

    static _Locale_impl* make_classic_locale();

    locale::facet** facets;
    size_t _M_size;
    LibraryString_009E54C0 name;
};
inline _Locale_impl::_Locale_impl(const char* s) : name(s) {}

template <class T>
union FacetBuffer_009E54C0
{
    char bytes[sizeof(T)];
    double align;
};

// The storage of the classic locale and its facets.
extern FacetBuffer_009E54C0<_Locale_impl> g_classicLocale_009E54C0;
extern locale::facet* g_classicFacets_009E54C0[];
extern _Messages g_nullMessages_009E54C0;
extern FacetBuffer_009E54C0<ctype<char> > g_ctypeChar_009E54C0;
extern FacetBuffer_009E54C0<collate<char> > g_collateChar_009E54C0;
extern FacetBuffer_009E54C0<codecvt<char, char, mbstate_t> > g_codecvtChar_009E54C0;
extern FacetBuffer_009E54C0<numpunct<char> > g_numpunctChar_009E54C0;
extern FacetBuffer_009E54C0<num_get<char, istreambuf_iterator<char, char_traits<char> > > > g_numGetChar_009E54C0;
extern FacetBuffer_009E54C0<num_put<char, ostreambuf_iterator<char, char_traits<char> > > > g_numPutChar_009E54C0;
extern FacetBuffer_009E54C0<time_get<char, istreambuf_iterator<char, char_traits<char> > > > g_timeGetChar_009E54C0;
extern FacetBuffer_009E54C0<time_put<char, ostreambuf_iterator<char, char_traits<char> > > > g_timePutChar_009E54C0;
extern FacetBuffer_009E54C0<moneypunct<char, true> > g_moneypunctIntlChar_009E54C0;
extern FacetBuffer_009E54C0<moneypunct<char, false> > g_moneypunctChar_009E54C0;
extern FacetBuffer_009E54C0<money_get<char, istreambuf_iterator<char, char_traits<char> > > > g_moneyGetChar_009E54C0;
extern FacetBuffer_009E54C0<money_put<char, ostreambuf_iterator<char, char_traits<char> > > > g_moneyPutChar_009E54C0;
extern FacetBuffer_009E54C0<messages<char> > g_messagesChar_009E54C0;
extern FacetBuffer_009E54C0<ctype<wchar_t> > g_ctypeWchar_009E54C0;
extern FacetBuffer_009E54C0<collate<wchar_t> > g_collateWchar_009E54C0;
extern FacetBuffer_009E54C0<codecvt<wchar_t, char, mbstate_t> > g_codecvtWchar_009E54C0;
extern FacetBuffer_009E54C0<numpunct<wchar_t> > g_numpunctWchar_009E54C0;
extern FacetBuffer_009E54C0<num_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_numGetWchar_009E54C0;
extern FacetBuffer_009E54C0<num_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_numPutWchar_009E54C0;
extern FacetBuffer_009E54C0<time_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_timeGetWchar_009E54C0;
extern FacetBuffer_009E54C0<time_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_timePutWchar_009E54C0;
extern FacetBuffer_009E54C0<moneypunct<wchar_t, true> > g_moneypunctIntlWchar_009E54C0;
extern FacetBuffer_009E54C0<moneypunct<wchar_t, false> > g_moneypunctWchar_009E54C0;
extern FacetBuffer_009E54C0<money_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_moneyGetWchar_009E54C0;
extern FacetBuffer_009E54C0<money_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > > > g_moneyPutWchar_009E54C0;
extern FacetBuffer_009E54C0<messages<wchar_t> > g_messagesWchar_009E54C0;

#pragma code_seg(".text$009E54C0")
_Locale_impl* _Locale_impl::make_classic_locale()
{
    _Locale_impl* classic = (_Locale_impl*)&g_classicLocale_009E54C0;

    new (classic) _Locale_impl("C");

    classic->facets = g_classicFacets_009E54C0;
    classic->_M_size = locale::id::_S_max;

    new (&g_ctypeChar_009E54C0) ctype<char>(0, false, 1);
    new (&g_collateChar_009E54C0) collate<char>(1);
    new (&g_codecvtChar_009E54C0) codecvt<char, char, mbstate_t>(1);
    new (&g_numpunctChar_009E54C0) numpunct<char>(1);
    new (&g_numGetChar_009E54C0) num_get<char, istreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_numPutChar_009E54C0) num_put<char, ostreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_timeGetChar_009E54C0) time_get<char, istreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_timePutChar_009E54C0) time_put<char, ostreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_moneypunctIntlChar_009E54C0) moneypunct<char, true>(1);
    new (&g_moneypunctChar_009E54C0) moneypunct<char, false>(1);
    new (&g_moneyGetChar_009E54C0) money_get<char, istreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_moneyPutChar_009E54C0) money_put<char, ostreambuf_iterator<char, char_traits<char> > >(1);
    new (&g_messagesChar_009E54C0) messages<char>(&g_nullMessages_009E54C0);

    new (&g_ctypeWchar_009E54C0) ctype<wchar_t>(1);
    new (&g_collateWchar_009E54C0) collate<wchar_t>(1);
    new (&g_codecvtWchar_009E54C0) codecvt<wchar_t, char, mbstate_t>(1);
    new (&g_numpunctWchar_009E54C0) numpunct<wchar_t>(1);
    new (&g_numGetWchar_009E54C0) num_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_numPutWchar_009E54C0) num_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_timeGetWchar_009E54C0) time_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_timePutWchar_009E54C0) time_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_messagesWchar_009E54C0) messages<wchar_t>(&g_nullMessages_009E54C0);
    new (&g_moneypunctIntlWchar_009E54C0) moneypunct<wchar_t, true>(1);
    new (&g_moneypunctWchar_009E54C0) moneypunct<wchar_t, false>(1);
    new (&g_moneyGetWchar_009E54C0) money_get<wchar_t, istreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);
    new (&g_moneyPutWchar_009E54C0) money_put<wchar_t, ostreambuf_iterator<wchar_t, char_traits<wchar_t> > >(1);

    return classic;
}
#pragma code_seg()

_STLP_END_NAMESPACE
// submitted: alfrothull; model claude-opus-5-6
