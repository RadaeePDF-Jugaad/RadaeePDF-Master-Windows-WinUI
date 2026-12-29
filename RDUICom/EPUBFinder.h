#pragma once

#include "RDUILib.EPUBFinder.g.h"
#include "UICom.h"
#include "UIEPUB.h"

namespace winrt::RDUILib::implementation
{
    struct EPUBFinder : EPUBFinderT<EPUBFinder>
    {
        EPUBFinder(int64_t hand)
        {
            m_hand = (EPUB_FINDER)hand;
        }
        ~EPUBFinder()
        {
            Close();
        }
        int64_t Handle() { return (int64_t)m_hand; }
        /// <summary>
        /// Get find count in current page.
        /// </summary>
        int GetCount()
        {
            return EPUB_Page_findGetCount(m_hand);
        }
        /// <summary>
        /// Get first char index of a result, see EPUBPage.ObjsGetString.
        /// </summary>
        int GetFirstChar(int index)
        {
            return EPUB_Page_findGetFirstChar(m_hand, index);
        }
        /// <summary>
        /// Get last char index of a result, see EPUBPage.ObjsGetString.
        /// </summary>
        int GetLastChar(int index)
        {
            return EPUB_Page_findGetEndChar(m_hand, index);
        }
        /// <summary>
        /// Free the find session.
        /// </summary>
        void Close()
        {
            if (m_hand)
            {
                EPUB_Page_findClose(m_hand);
                m_hand = NULL;
            }
        }
        EPUB_FINDER m_hand;
    };
}

namespace winrt::RDUILib::factory_implementation
{
    struct EPUBFinder : EPUBFinderT<EPUBFinder, implementation::EPUBFinder>
    {
    };
}
