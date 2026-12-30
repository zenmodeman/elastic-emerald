"""Fit generated text to the current Sheets column widths without changing values."""

from itertools import groupby
from math import ceil


def _width(text: str) -> float:
    """Approximate sans-serif glyph advances in ems, including narrow punctuation."""
    total = 0.0
    for char in text:
        if char in "ilI.,:;!'| ":
            total += 0.28
        elif char in "frt()-/":
            total += 0.36
        elif char in "MWmw@":
            total += 0.88
        elif char.isupper():
            total += 0.70
        else:
            total += 0.56
    return total


def _text_height(text: str, width: int, font: dict) -> int:
    # Convert points to CSS pixels. Allow for cell padding and round up line spacing.
    pixels = font.get("fontSize", 10) * 96 / 72
    capacity = max(1, width - 8) / (pixels * (1.08 if font.get("bold") else 1))
    lines = 0
    for paragraph in text.split("\n"):
        lines += 1
        used = 0.0
        for word in paragraph.split():
            size = _width(word)
            if used and used + 0.28 + size > capacity:
                lines += 1
                used = 0
            if size > capacity:
                extra = ceil(size / capacity) - 1
                lines += extra
                size -= extra * capacity
            used += (0.28 if used else 0) + size
    return 6 + lines * ceil(pixels * 1.35)


def _runs(rows):
    for _, group in groupby(enumerate(sorted(rows)), lambda pair: pair[1] - pair[0]):
        indices = [row for _, row in group]
        yield indices[0], indices[-1] + 1


def fit_rows(workbook, sheet, values, rows, first_column, end_column):
    """Fit zero-based data rows. Keep image space and skip headers and unmapped rows."""
    rows = sorted(set(rows))
    if not rows:
        return
    if rows[0] < 1:
        raise ValueError("Do not resize the header")
    last = chr(64 + end_column)
    grid = workbook.fetch_sheet_metadata(params={
        "ranges": f"{sheet.title}!A1:{last}{rows[-1] + 1}",
        "fields": "sheets(data(columnMetadata(pixelSize),rowMetadata(pixelSize),rowData(values(effectiveFormat(textFormat(fontSize,bold),wrapStrategy)))))",
    })["sheets"][0]["data"][0]
    widths = [col.get("pixelSize", 100) for col in grid["columnMetadata"]]
    heights = {}
    wrap = []
    for row in rows:
        cells = grid["rowData"][row].get("values", [])
        current = grid["rowMetadata"][row].get("pixelSize", 21)
        # Leave room for sprites and preserve authored image and note space on other tabs.
        height = 96 if sheet.title == "PokemonMovesetsUnreleased" else current
        for column in range(first_column, min(end_column, len(values[row]))):
            text = str(values[row][column])
            if not text or text.startswith("="):
                continue
            fmt = cells[column].get("effectiveFormat", {}) if column < len(cells) else {}
            if fmt.get("wrapStrategy") != "WRAP":
                wrap.append(row)
            height = max(height, _text_height(text, widths[column], fmt.get("textFormat", {})))
        if height != current:
            heights[row] = height

    requests = []
    for start, end in _runs(set(wrap)):
        requests.append({"repeatCell": {
            "range": {"sheetId": sheet.id, "startRowIndex": start, "endRowIndex": end,
                      "startColumnIndex": first_column, "endColumnIndex": end_column},
            "cell": {"userEnteredFormat": {"wrapStrategy": "WRAP"}},
            "fields": "userEnteredFormat.wrapStrategy",
        }})
    for height, group in groupby(heights, key=heights.get):
        for start, end in _runs(group):
            requests.append({"updateDimensionProperties": {
                "range": {"sheetId": sheet.id, "dimension": "ROWS",
                          "startIndex": start, "endIndex": end},
                "properties": {"pixelSize": height}, "fields": "pixelSize",
            }})
    for offset in range(0, len(requests), 400):
        workbook.batch_update({"requests": requests[offset:offset + 400]})
    print(f"{sheet.title}: resized {len(heights)} rows and wrapped {len(set(wrap))} rows.")
