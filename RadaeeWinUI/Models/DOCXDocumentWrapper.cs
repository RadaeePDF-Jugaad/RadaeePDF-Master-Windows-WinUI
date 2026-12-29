using RDUILib;

namespace RadaeeWinUI.Models
{
    public class DOCXDocumentWrapper : IRenderableDocument
    {
        private sealed class RenderablePage : IRenderablePage
        {
            private readonly DOCXPage _page;

            public RenderablePage(DOCXPage page)
            {
                _page = page;
            }

            public bool Render(RDDIB dib, float scale, int orgx, int orgy, int quality)
            {
                _page.RenderPrepare(dib);
                return _page.Render(dib, scale, orgx, orgy, quality);
            }
        }

        private readonly DOCXDoc _docxDoc;
        private bool _isOpened;

        public DOCXDocumentWrapper(DOCXDoc docxDoc)
        {
            _docxDoc = docxDoc;
            _isOpened = true;
        }

        public DocumentType Type => DocumentType.DOCX;

        public int PageCount => _docxDoc.PageCount;

        public bool IsOpened => _isOpened;

        public float GetPageWidth(int pageIndex)
        {
            return _docxDoc.GetPageWidth(pageIndex);
        }

        public float GetPageHeight(int pageIndex)
        {
            return _docxDoc.GetPageHeight(pageIndex);
        }

        public IRenderablePage? GetRenderablePage(int pageIndex)
        {
            if (!_isOpened)
                return null;
            DOCXPage page = _docxDoc.GetPage(pageIndex);
            return page != null ? new RenderablePage(page) : null;
        }

        public void Close()
        {
            _docxDoc.Close();
            _isOpened = false;
        }

        public DOCXDoc InnerDoc => _docxDoc;
    }
}
