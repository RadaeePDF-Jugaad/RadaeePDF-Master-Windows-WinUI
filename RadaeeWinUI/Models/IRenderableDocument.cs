namespace RadaeeWinUI.Models
{
    /// <summary>
    /// A document whose pages are shown by the DOCX view stack (DOCX, EPUB).
    /// </summary>
    public interface IRenderableDocument : IDocument
    {
        /// <summary>
        /// Get a page to render.
        /// </summary>
        /// <returns>The page, or null if the index is out of range or the document is closed.</returns>
        IRenderablePage? GetRenderablePage(int pageIndex);

        /// <summary>
        /// True to show the pages that are in the page cache while the view is scrolling.
        /// False (default): every page waits for the end of the scrolling.
        /// </summary>
        bool ShowCachedPagesWhileScrolling => false;
    }
}
