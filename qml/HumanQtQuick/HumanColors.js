.pragma library

function clamp(v) {
    return Math.max(0, Math.min(1, v))
}

function gray(c) {
    return (11*c.r + 16*c.g + 5*c.b) / 32
}

function adapt(c, r, g, b, rr, rg, rb, direction) {
    return Qt.rgba(
        clamp(c.r + direction * (r-rr)/255),
        clamp(c.g + direction * (g-rg)/255),
        clamp(c.b + direction * (b-rb)/255),
        1
    )
}

function neutral(c, r, g, b) {
    return adapt(c, r, g, b, 237, 236, 235,
                 gray(c) < 128/255 ? -1 : 1)
}

function accent(c, r, g, b) {
    return adapt(c, r, g, b, 134, 171, 217, 1)
}

function tooltipBorder(bg, fg) {
    if (gray(bg) < 128/255) {
        return Qt.rgba(
            bg.r * 0.65 + fg.r * 0.35,
            bg.g * 0.65 + fg.g * 0.35,
            bg.b * 0.65 + fg.b * 0.35, 1)
    }

    return adapt(bg, 192, 192, 76,
                 245, 245, 181, 1)
}
