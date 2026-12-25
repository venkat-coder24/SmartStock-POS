import re
from xml.sax.saxutils import escape
from datetime import datetime

from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER, TA_LEFT
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.units import mm
from reportlab.platypus import (
    SimpleDocTemplate, Paragraph, Spacer, PageBreak,
    Table, TableStyle, KeepTogether
)

SOURCE = "docs/technical_report.md"
OUTPUT = "docs/SmartStock_POS_Technical_Report.pdf"

with open(SOURCE, "r", encoding="utf-8") as f:
    lines = f.readlines()

# Remove terminal command/output lines from the pasted report, if present.
lines = [
    line.rstrip()
    for line in lines
    if not line.startswith("@venkat-coder24")
]

# Extract project metadata from the opening section.
metadata = {}
for line in lines[:15]:
    match = re.match(r"\*\*(.*?):\*\*\s*(.*)", line)
    if match:
        metadata[match.group(1)] = match.group(2)

# Start the main report after its opening title and metadata.
start = next(
    (i + 1 for i, line in enumerate(lines) if line.strip() == "---"),
    0
)
body = lines[start:]

NAVY = colors.HexColor("#17365D")
BLUE = colors.HexColor("#2874A6")
LIGHT_BLUE = colors.HexColor("#EAF1F8")
DARK = colors.HexColor("#263238")
GREY = colors.HexColor("#667085")
BORDER = colors.HexColor("#D5DDE5")

styles = getSampleStyleSheet()

styles.add(ParagraphStyle(
    name="Section",
    parent=styles["Heading1"],
    fontName="Helvetica-Bold",
    fontSize=10,
    leading=11,
    textColor=NAVY,
    spaceBefore=1,
    spaceAfter=1,
    keepWithNext=True
))

styles.add(ParagraphStyle(
    name="Subsection",
    parent=styles["Heading2"],
    fontName="Helvetica-Bold",
    fontSize=8,
    leading=8.5,
    textColor=BLUE,
    spaceBefore=1,
    spaceAfter=1,
    keepWithNext=True
))

styles.add(ParagraphStyle(
    name="MinorHeading",
    parent=styles["Heading3"],
    fontName="Helvetica-Bold",
    fontSize=8,
    leading=8.5,
    textColor=DARK,
    spaceBefore=1,
    spaceAfter=1,
    keepWithNext=True
))

styles.add(ParagraphStyle(
    name="ReportBody",
    parent=styles["BodyText"],
    fontName="Helvetica",
    fontSize=7.0,
    leading=7.2,
    textColor=DARK,
    spaceAfter=0.5,
    alignment=TA_LEFT
))

styles.add(ParagraphStyle(
    name="ReportBullet",
    parent=styles["ReportBody"],
    leftIndent=12,
    firstLineIndent=-8,
    spaceAfter=1
))

styles.add(ParagraphStyle(
    name="TableText",
    parent=styles["ReportBody"],
    fontSize=6.1,
    leading=6.3,
    spaceAfter=0
))

styles.add(ParagraphStyle(
    name="TableHeader",
    parent=styles["TableText"],
    fontName="Helvetica-Bold",
    textColor=colors.white
))

styles.add(ParagraphStyle(
    name="CoverTitle",
    fontName="Helvetica-Bold",
    fontSize=22,
    leading=26,
    textColor=NAVY,
    alignment=TA_CENTER
))

styles.add(ParagraphStyle(
    name="CoverSubtitle",
    fontName="Helvetica",
    fontSize=12,
    leading=15,
    textColor=BLUE,
    alignment=TA_CENTER
))

styles.add(ParagraphStyle(
    name="CoverMeta",
    fontName="Helvetica",
    fontSize=8.5,
    leading=12,
    textColor=DARK,
    alignment=TA_CENTER
))

def inline_markup(text):
    text = escape(text)
    text = re.sub(r"\*\*(.*?)\*\*", r"<b>\1</b>", text)
    text = re.sub(r"`(.*?)`", r"<font name='Courier'>\1</font>", text)
    return text

def make_table(rows, width):
    parsed = []
    for row_index, row in enumerate(rows):
        cells = [c.strip() for c in row.strip().strip("|").split("|")]
        if all(re.fullmatch(r":?-{3,}:?", c) for c in cells):
            continue

        style = "TableHeader" if row_index == 0 else "TableText"
        parsed.append([
            Paragraph(inline_markup(cell), styles[style])
            for cell in cells
        ])

    if not parsed:
        return Spacer(1, 1)

    count = max(len(row) for row in parsed)
    col_widths = [width / count] * count

    table = Table(
        parsed,
        colWidths=col_widths,
        repeatRows=1,
        hAlign="LEFT"
    )
    table.setStyle(TableStyle([
        ("BACKGROUND", (0, 0), (-1, 0), NAVY),
        ("TEXTCOLOR", (0, 0), (-1, 0), colors.white),
        ("BACKGROUND", (0, 1), (-1, -1), colors.white),
        ("GRID", (0, 0), (-1, -1), 0.35, BORDER),
        ("VALIGN", (0, 0), (-1, -1), "TOP"),
        ("LEFTPADDING", (0, 0), (-1, -1), 5),
        ("RIGHTPADDING", (0, 0), (-1, -1), 5),
        ("TOPPADDING", (0, 0), (-1, -1), 1.5),
        ("BOTTOMPADDING", (0, 0), (-1, -1), 1.5),
    ]))
    return table

story = []

# Cover page
story.append(Spacer(1, 3 * mm))
story.append(Paragraph("SMARTSTOCK POS", styles["CoverTitle"]))
story.append(Spacer(1, 2 * mm))
story.append(Paragraph(
    "Intelligent Retail Billing and<br/>Inventory Management System",
    styles["CoverSubtitle"]
))
story.append(Spacer(1, 2 * mm))

line = Table([[""]], colWidths=[100 * mm], rowHeights=[1.2])
line.setStyle(TableStyle([
    ("BACKGROUND", (0, 0), (-1, -1), BLUE)
]))
story.append(line)
story.append(Spacer(1, 2 * mm))

cover_items = [
    ("Subject", metadata.get("Subject", "Data Structures Using C++")),
    ("Project", metadata.get("Project", "Retail Billing and Inventory Management")),
    ("Programming Language", metadata.get("Language", "C++17")),
    ("Dataset Size", metadata.get("Dataset Size", "10,000 Products")),
    ("Project Type", metadata.get("Project Type", "Modular Console-Based Application")),
]

for label, value in cover_items:
    story.append(Paragraph(
        f"<b>{escape(label)}:</b> {escape(value)}",
        styles["CoverMeta"]
    ))

story.append(Spacer(1, 3 * mm))
story.append(Paragraph(
    "TECHNICAL PROJECT REPORT",
    ParagraphStyle(
        "CoverLabel",
        parent=styles["CoverMeta"],
        fontName="Helvetica-Bold",
        fontSize=11,
        textColor=NAVY
    )
))
# Compact cover: report continues on the same page

# Main report parser
i = 0
while i < len(body):
    line = body[i].strip()

    if not line or line == "---":
        i += 1
        continue

    # Markdown tables
    if line.startswith("|"):
        rows = []
        while i < len(body) and body[i].strip().startswith("|"):
            rows.append(body[i].strip())
            i += 1
        story.append(make_table(rows, 170 * mm))
        story.append(Spacer(1, 2))
        continue

    # Headings
    heading = re.match(r"^(#{1,3})\s+(.*)", line)
    if heading:
        level = len(heading.group(1))
        text = inline_markup(heading.group(2))
        style = {
            1: "Section",
            2: "Subsection",
            3: "MinorHeading"
        }[level]
        story.append(Paragraph(text, styles[style]))
        i += 1
        continue

    # Bullet list
    if line.startswith("- "):
        story.append(Paragraph(
            "&#8226; " + inline_markup(line[2:]),
            styles["ReportBullet"]
        ))
        i += 1
        continue

    # Numbered list
    numbered = re.match(r"^(\d+)\.\s+(.*)", line)
    if numbered:
        story.append(Paragraph(
            f"<b>{numbered.group(1)}.</b> " +
            inline_markup(numbered.group(2)),
            styles["ReportBullet"]
        ))
        i += 1
        continue

    # Normal paragraph; combine wrapped Markdown lines.
    paragraph_lines = [line]
    i += 1
    while i < len(body):
        nxt = body[i].strip()
        if (
            not nxt
            or nxt == "---"
            or nxt.startswith("|")
            or re.match(r"^#{1,3}\s+", nxt)
            or nxt.startswith("- ")
            or re.match(r"^\d+\.\s+", nxt)
        ):
            break
        paragraph_lines.append(nxt)
        i += 1

    paragraph = " ".join(paragraph_lines)
    story.append(Paragraph(
        inline_markup(paragraph),
        styles["ReportBody"]
    ))

def add_page_number(canvas, doc):
    page = canvas.getPageNumber()
    if page == 1:
        return

    canvas.saveState()
    page_width, page_height = A4

    canvas.setStrokeColor(BORDER)
    canvas.setLineWidth(0.5)
    canvas.line(20 * mm, 15 * mm, page_width - 20 * mm, 15 * mm)

    canvas.setFont("Helvetica", 7.5)
    canvas.setFillColor(GREY)
    canvas.drawString(20 * mm, 10 * mm, "SMARTSTOCK POS | TECHNICAL REPORT")
    canvas.drawRightString(
        page_width - 20 * mm,
        10 * mm,
        f"Page {page}"
    )
    canvas.restoreState()

doc = SimpleDocTemplate(
    OUTPUT,
    pagesize=A4,
    rightMargin=12 * mm,
    leftMargin=12 * mm,
    topMargin=6 * mm,
    bottomMargin=6 * mm,
    title="SmartStock POS - Technical Project Report",
    author="SmartStock POS Project"
)

doc.build(
    story,
    onFirstPage=add_page_number,
    onLaterPages=add_page_number
)

print("PDF report created successfully!")
print("Output:", OUTPUT)
