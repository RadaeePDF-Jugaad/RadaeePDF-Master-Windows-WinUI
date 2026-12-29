using RDUILib;

namespace RadaeeWinUI.Models
{
    /// <summary>
    /// A page that renders itself into a DIB.
    /// Lets the DOCX view stack and DOCXRenderService render any document format
    /// that has its own page renderer (DOCX, EPUB).
    /// </summary>
    public interface IRenderablePage
    {
        /// <summary>
        /// Tile size in pixels this page needs, or 0 (default) to use RenderOptions.TileSize.
        /// For formats whose native renderer processes the whole page on every call,
        /// whatever the size of the DIB: small tiles multiply the render time.
        /// Tiles of such a page can be as big as the page and are not kept in the tile cache.
        /// </summary>
        int PreferredTileSize => 0;

        /// <summary>
        /// Render the page into the DIB.
        /// </summary>
        /// <param name="dib">Target DIB, already filled with the background color.</param>
        /// <param name="scale">Scale from page coordinates to pixels.</param>
        /// <param name="orgx">X pixel offset of the DIB within the scaled page.</param>
        /// <param name="orgy">Y pixel offset of the DIB within the scaled page.</param>
        /// <param name="quality">0: poor, 1: normal, 2: best. Formats without quality ignore it.</param>
        /// <returns>True if succeeded.</returns>
        bool Render(RDDIB dib, float scale, int orgx, int orgy, int quality);
    }
}
