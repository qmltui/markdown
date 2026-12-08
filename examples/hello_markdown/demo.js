/** @param {Runner} app */
function main(app) {
    app.waitForText("QmlTui.Markdown");
    app.marker("Modern Style + MdBlock Card");
    app.sleep(850);

    app.marker("Classic Style (Boxed Code & Tables)");
    app.press("S");
    app.waitForText("Style: Classic");
    app.sleep(850);

    app.marker("Minimal Style");
    app.press("S");
    app.waitForText("Style: Minimal");
    app.sleep(700);

    app.marker("Line Numbers & Wrapping");
    app.press("S");
    app.waitForText("Style: Modern");
    app.press("L");
    app.press("W");
    app.sleep(700);

    app.press("J");
    app.sleep(250);
    app.press("J");
    app.sleep(250);
    app.press("J");
    app.sleep(250);
    app.press("J");
    app.sleep(250);
    app.press("J");
    app.sleep(250);
    app.press("J");
    app.sleep(250);
    app.press("J");
    app.sleep(750);

    app.stopRecording();
}
