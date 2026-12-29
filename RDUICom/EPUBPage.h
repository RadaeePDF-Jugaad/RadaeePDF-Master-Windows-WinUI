#pragma once

#include "RDUILib.EPUBPage.g.h"
#include "UICom.h"
#include "UIEPUB.h"
#include "EPUBFinder.h"

namespace winrt::RDUILib::implementation
{
    /// <summary>
    /// Page of an EPUB document.
    /// The native page is owned by the document and is valid until EPUBDoc.Close.
    /// The destructor does not call EPUB_Page_close: it may run on the finalizer thread after the
    /// document is closed, when the native page is already freed. Call Close() explicitly to free
    /// the text objects loaded by ObjsStart(), while the document is still opened.
    /// </summary>
    struct EPUBPage : EPUBPageT<EPUBPage>
    {
        EPUBPage(int64_t hand)
        {
            m_hand = (EPUB_PAGE)hand;
        }
        int64_t Handle() { return (int64_t)m_hand; }
        /// <summary>
        /// Render page to the DIB. There is no RenderPrepare and no quality parameter:
        /// the caller fills the DIB with the background color before rendering.
        /// </summary>
        bool Render(RDDIB dib, float scale, int orgx, int orgy)
        {
            if (!m_hand || !dib) return false;
            return EPUB_Page_render(m_hand, (PDF_DIB)dib.Handle(), scale, orgx, orgy);
        }
        /// <summary>
        /// Load text objects of the page. A standard license is required.
        /// </summary>
        void ObjsStart()
        {
            EPUB_Page_objsStart(m_hand);
        }
        int ObjsGetCharCount()
        {
            return EPUB_Page_objsGetCharCount(m_hand);
        }
        int ObjsGetCharUnicode(int index)
        {
            return EPUB_Page_objsGetCharUnicode(m_hand, index);
        }
        /// <summary>
        /// Char box in page coordinates (top-down: y grows downward, unlike PDF).
        /// </summary>
        RDRect ObjsGetCharRect(int index)
        {
            RDRect rect = {};
            EPUB_Page_objsGetCharRect(m_hand, index, (PDF_RECT*)&rect);
            return rect;
        }
        /// <summary>
        /// Index of the char nearest to the point (page coordinates), or -1.
        /// </summary>
        int ObjsGetCharIndex(float x, float y)
        {
            PDF_POINT pt;
            pt.x = x;
            pt.y = y;
            return EPUB_Page_objsGetCharIndex(m_hand, pt);
        }
        int ObjsAlignWord(int index, int dir)
        {
            return EPUB_Page_objsAlignWord(m_hand, index, dir);
        }
        winrt::hstring ObjsGetString(int from, int to)
        {
            return EPUB_Page_objsGetString(m_hand, from, to);
        }
        winrt::RDUILib::EPUBFinder GetFinder(winrt::hstring key, bool match_case, bool whole_word)
        {
            EPUB_FINDER find = EPUB_Page_findOpen(m_hand, key, match_case, whole_word);
            if (!find) return nullptr;
            return winrt::make<implementation::EPUBFinder>((int64_t)find);
        }
        winrt::RDUILib::EPUBFinder GetFinder(winrt::hstring key, bool match_case, bool whole_word, bool skip_blanks)
        {
            EPUB_FINDER find = EPUB_Page_findOpen2(m_hand, key, match_case, whole_word, skip_blanks);
            if (!find) return nullptr;
            return winrt::make<implementation::EPUBFinder>((int64_t)find);
        }
        /// <summary>
        /// Free the text objects loaded by ObjsStart(). The page itself stays valid.
        /// </summary>
        void Close()
        {
            if (m_hand)
                EPUB_Page_close(m_hand);
        }
        EPUB_PAGE m_hand;
    };
}

namespace winrt::RDUILib::factory_implementation
{
    struct EPUBPage : EPUBPageT<EPUBPage, implementation::EPUBPage>
    {
    };
}
