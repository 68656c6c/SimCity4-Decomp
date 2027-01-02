// flags: o1
// cGZPersistBinaryWriter (clsid 0xBB100367, vtable 0x00ADA210): writes
// serialized resources to a binary stream. As with the reader, every write
// takes a leading argument it does not use (presumably the field name the
// ASCII writer prints). Output goes to the stream of the writer on top of a
// stack of surveyor writers (cGZPersistSurveyorWriter, clsid 0xBB194C78, which
// WriteRoot() creates through COM and runs first to collect the objects and
// dependent resources). Names marked (inferred) come from evidence, not symbols.
#include <deque>
#include <stddef.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZOStream.h"
#include "cIGZPersistSerializableReferent.h"
#include "cIGZPersistSurveyorWriter.h"
#include "cGZPersistBinaryWriter.h"

class cIGZPersistResource2;

// The stack of surveyors is a deque whose constructor (0x0089223D) and
// destructor (0x00983105) the original did not inline.

template class std::deque<cRZAutoRefCount<cIGZPersistSurveyorWriter> >;

#pragma code_seg()

#pragma code_seg(".text$00983291")
cGZPersistBinaryWriter::~cGZPersistBinaryWriter()
{
}

#pragma code_seg()
// @place 00982B23 ?_M_pop_back_aux@?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@IAEXXZ
// @place 00982B93 ??$__destroy_aux@U?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@0@0ABU__false_type@0@@Z
// @place 00982BD7 ?pop_back@?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@QAEXXZ
// @place 00982D19 ??$__destroy@U?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@YAXU?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@0@0PAV?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@Z
// @place 00983133 ?_M_push_back_aux_v@?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@IAEXABV?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@Z
// @place 00982D46 ??$_Destroy@U?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@0@0@Z
// @place 00983105 ??1?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@QAE@XZ
// @place 009832AD ?push_back@?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@QAEXABV?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@Z
