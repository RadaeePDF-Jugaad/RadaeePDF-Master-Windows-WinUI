#pragma once

#include "RDUILib.EPUBDoc.g.h"
#include "UICom.h"
#include "UIEPUB.h"
#include "EPUBPage.h"
#include "EPUBNav.h"

namespace winrt::RDUILib::implementation
{
    /// <summary>
    /// EPUB document. All pages have the same size (A4, as in the UWP and Android versions).
    /// </summary>
    struct EPUBDoc : EPUBDocT<EPUBDoc>
    {
        static constexpr float PAGE_W = 210 * 72 / 25.4f;
        static constexpr float PAGE_H = 297 * 72 / 25.4f;

        EPUBDoc()
        {
            m_doc = NULL;
        }
        ~EPUBDoc()
        {
            Close();
        }
        /// <summary>
        /// Open document from file path.
        /// </summary>
        /// <returns>0 (err_ok) if succeeded, err_open if the native open failed,
        /// err_bad_file if the book has no page.</returns>
        int32_t OpenPath(winrt::hstring path, winrt::hstring password)
        {
            Close();
            return attach(EPUB_Document_openPath(path, password, PAGE_W, PAGE_H));
        }
        /// <summary>
        /// Open document from stream.
        /// </summary>
        /// <returns>0 (err_ok) if succeeded, err_invalid_para for a null stream,
        /// err_open if the native open failed, err_bad_file if the book has no page.</returns>
        int32_t Open(IRandomAccessStream stream, winrt::hstring password)
        {
            Close();
            if (!stream) return err_invalid_para;
            return attach(EPUB_Document_open(stream, password, PAGE_W, PAGE_H));
        }
        bool IsOpened()
        {
            return m_doc != NULL;
        }
        int32_t PageCount()
        {
            if (!m_doc) return 0;
            return EPUB_Document_getPageCount(m_doc);
        }
        float PageWidth()
        {
            return PAGE_W;
        }
        float PageHeight()
        {
            return PAGE_H;
        }
        /// <summary>
        /// Get a page. The page is valid until Close().
        /// </summary>
        /// <returns>Page object, or null if pageno is out of range.</returns>
        winrt::RDUILib::EPUBPage GetPage(int32_t pageno)
        {
            if (!m_doc || pageno < 0 || pageno >= PageCount()) return nullptr;
            EPUB_PAGE page = EPUB_Document_getPage(m_doc, pageno);
            if (!page) return nullptr;
            return winrt::make<implementation::EPUBPage>((int64_t)page);
        }
        /// <summary>
        /// First item of the table of contents (siblings through Next).
        /// </summary>
        /// <returns>First item, or null if the book has no table of contents.</returns>
        winrt::RDUILib::EPUBNav GetRootNav()
        {
            if (!m_doc) return nullptr;
            return EPUBNav::create(m_doc, EPUB_Document_getRootNav(m_doc));
        }
        /// <summary>
        /// Append all pages to an opened, writable PDF document. A premium license is required.
        /// </summary>
        bool ExportPDF(PDFDoc pdf)
        {
            if (!m_doc || !pdf) return false;
            return EPUB_Document_exportPDF(m_doc, (PDF_DOC)pdf.Handle());
        }
        void Close()
        {
            if (m_doc)
            {
                EPUB_Document_close(m_doc);
                m_doc = NULL;
            }
        }
        EPUB_DOC m_doc;
    private:
        /// <summary>
        /// Keep a newly opened document. The native open also "succeeds" on files it cannot read
        /// (not a zip, no container, bad rootfile path...) and then gives a document with no page:
        /// such a document is refused.
        /// </summary>
        int32_t attach(EPUB_DOC doc)
        {
            if (!doc) return err_open;
            if (EPUB_Document_getPageCount(doc) <= 0)
            {
                EPUB_Document_close(doc);
                return err_bad_file;
            }
            m_doc = doc;
            return err_ok;
        }
    };
}

namespace winrt::RDUILib::factory_implementation
{
    struct EPUBDoc : EPUBDocT<EPUBDoc, implementation::EPUBDoc>
    {
    };
}
