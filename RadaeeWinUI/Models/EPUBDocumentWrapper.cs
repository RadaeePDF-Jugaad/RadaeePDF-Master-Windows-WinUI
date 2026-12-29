using RDUILib;

namespace RadaeeWinUI.Models
{
    /// <summary>
    /// EPUB document, shown by the DOCX view stack.
    /// All pages have the same size, fixed when the document is opened.
    /// </summary>
    public class EPUBDocumentWrapper : IRenderableDocument
    {
        private sealed class RenderablePage : IRenderablePage
        {
            // EPUB_Page_render costs almost the same for a small tile as for the whole page:
            // render the page in one call, and split it only at high zoom to limit the DIB size
            // (one block up to 4096 pixels, as in the UWP version).
            private const int MaxTileSize = 4096;

            private readonly EPUBPage _page;

            public RenderablePage(EPUBPage page)
            {
                _page = page;
            }

            public int PreferredTileSize => MaxTileSize;

            // EPUB has no render quality and no RenderPrepare; the DIB is already filled
            // with the background color by the render service.
            public bool Render(RDDIB dib, float scale, int orgx, int orgy, int quality)
            {
                return _page.Render(dib, scale, orgx, orgy);
            }
        }

        private readonly EPUBDoc _epubDoc;

        public EPUBDocumentWrapper(EPUBDoc epubDoc)
        {
            _epubDoc = epubDoc;
        }

        public DocumentType Type => DocumentType.EPUB;

        public bool ShowCachedPagesWhileScrolling => true;

        public int PageCount => _epubDoc.PageCount;

        public bool IsOpened => _epubDoc.IsOpened;

        public float GetPageWidth(int pageIndex)
        {
            return _epubDoc.PageWidth;
        }

        public float GetPageHeight(int pageIndex)
        {
            return _epubDoc.PageHeight;
        }

        public IRenderablePage? GetRenderablePage(int pageIndex)
        {
            // Pages belong to the native document: they must not be used after Close().
            EPUBPage page = _epubDoc.GetPage(pageIndex);
            return page != null ? new RenderablePage(page) : null;
        }

        public void Close()
        {
            _epubDoc.Close();
        }

        public EPUBDoc InnerDoc => _epubDoc;
    }
}
