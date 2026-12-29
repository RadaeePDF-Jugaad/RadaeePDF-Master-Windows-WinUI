#pragma once

#include "RDUILib.EPUBNav.g.h"
#include "UICom.h"
#include "UIEPUB.h"

namespace winrt::RDUILib::implementation
{
    /// <summary>
    /// Table of contents item of an EPUB document.
    /// Items are owned by the document: they are valid until EPUBDoc.Close.
    /// </summary>
    struct EPUBNav : EPUBNavT<EPUBNav>
    {
        EPUBNav(int64_t doc, int64_t hand)
        {
            m_doc = (EPUB_DOC)doc;
            m_hand = (EPUB_NAV)hand;
        }
        /// <summary>
        /// Next sibling item, or null if none.
        /// </summary>
        winrt::RDUILib::EPUBNav Next()
        {
            return create(m_doc, EPUB_Navigate_getNext(m_hand));
        }
        /// <summary>
        /// First child item, or null if none.
        /// </summary>
        winrt::RDUILib::EPUBNav Child()
        {
            return create(m_doc, EPUB_Navigate_getChild(m_hand));
        }
        /// <summary>
        /// Label of the item.
        /// </summary>
        winrt::hstring label()
        {
            return EPUB_Navigate_getLabel(m_hand);
        }
        /// <summary>
        /// 0 based page NO. the item points to, or -1 if unknown.
        /// </summary>
        int32_t dest()
        {
            return EPUB_Document_getNavPage(m_doc, m_hand);
        }
        static winrt::RDUILib::EPUBNav create(EPUB_DOC doc, EPUB_NAV hand)
        {
            if (!doc || !hand) return nullptr;
            return winrt::make<EPUBNav>((int64_t)doc, (int64_t)hand);
        }
    private:
        EPUB_DOC m_doc;
        EPUB_NAV m_hand;
    };
}

namespace winrt::RDUILib::factory_implementation
{
    struct EPUBNav : EPUBNavT<EPUBNav, implementation::EPUBNav>
    {
    };
}
