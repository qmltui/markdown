/** @param {Runner} app */
function main(app) {
    app.waitForText("QmlTui.Markdown");
    app.expectText("Style: Modern");
    app.expectText("MdBlock");
    app.expectText("strikethrough");

    app.press("S");
    app.waitForText("Style: Classic");
    app.press("J");
    app.press("J");
    app.press("J");
    app.waitForText("┌─ [ cpp ]");

    app.press("K");
    app.press("K");
    app.press("K");
    app.press("S");
    app.waitForText("Style: Minimal");

    app.press("S");
    app.waitForText("Style: Modern");

    app.press("L");
    app.waitForText("Lines: ON");

    app.press("W");
    app.waitForText("Wrap: ON");

    app.press("J");
    app.press("J");
    app.press("Q");
}
