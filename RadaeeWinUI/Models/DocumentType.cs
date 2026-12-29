namespace RadaeeWinUI.Models
{
    public enum DocumentType
    {
        PDF,
        DOCX,
        EPUB
    }

    public static class DocumentTypeExtensions
    {
        /// <summary>
        /// True if documents of this type are shown by the DOCX view stack
        /// (DOCXViewModel, Controls/DOCXView), see IRenderableDocument.
        /// </summary>
        public static bool UsesDOCXView(this DocumentType type)
        {
            return type == DocumentType.DOCX || type == DocumentType.EPUB;
        }
    }
}
