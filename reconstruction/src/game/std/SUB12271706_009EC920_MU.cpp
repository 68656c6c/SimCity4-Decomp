
// @place 009EC920 ??$InsertGroupingAux_009EC920@D@@YAHPAD0ABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@DDDH@Z
// std::__insert_grouping_aux for char: inserts the thousands separators of a locale into the digits
// [first, last) and returns the new length. grouping[0] is the size of the rightmost group and the
// last size repeats; *last must be 0 and the buffer must have room for the separators.
// (STLport 4.5.3/4.6.0, src/num_put.h.)
#include <string>

template <class Char_009EC920>
ptrdiff_t InsertGroupingAux_009EC920(Char_009EC920* first, Char_009EC920* last, const std::string& grouping, Char_009EC920 separator,
                            Char_009EC920 plus, Char_009EC920 minus, int baseChars)
{
    typedef std::string::size_type Index;

    if (first == last)
        return 0;

    int signLength = 0;
    if (*first == plus || *first == minus) {
        signLength = 1;
        ++first;
    }

    first += baseChars;             // skip "0x" and the like
    Index i = 0;
    Char_009EC920* group = last;             // one past the rightmost digit of the current group
    int groupSize = 0;
    while (true) {
        groupSize = i < grouping.size() ? grouping[i] : groupSize;
        ++i;
        if (groupSize <= 0 || groupSize >= group - first)
            break;

        // Make room for a separator before the group (the terminating 0 moves along).
        group -= groupSize;
        ++last;
        std::__copy_backward(group, last, last + 1, std::random_access_iterator_tag(), (ptrdiff_t*)0);
        *group = separator;
    }
    return (last - first) + signLength + baseChars;
}

template ptrdiff_t InsertGroupingAux_009EC920<char>(char*, char*, const std::string&, char, char, char, int);
// submitted: alfrothull; model claude-opus-5-6
