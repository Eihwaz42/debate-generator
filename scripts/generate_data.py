"""Generate a C++ header from the bilingual JSON question database."""

import json
from pathlib import Path

# Resolve project paths independently of the current working directory.
ROOT = Path(__file__).resolve().parent.parent
DATA = ROOT / "data"
OUTPUT = ROOT / "src/arduino/DebateGenerator/questions_data.h"

# Load the question database and category translations.
with open(DATA / "questions.json", encoding="utf-8") as file:
    questions = json.load(file)

with open(DATA / "translations.json", encoding="utf-8") as file:
    translations = json.load(file)

# Define the C++ question structure and begin the question array.
lines = [
    "#pragma once",
    "#include <stddef.h>",
    "",
    "struct Question {",
    "    const char *id;",
    "    const char *category;",
    "    const char *en;",
    "    const char *fr;",
    "    const char *source;",
    "};",
    "",
    "static const Question QUESTIONS[] = {"
]

# Flatten the nested JSON database into a C++ array.
for category, category_questions in questions.items():
    for question_id, question in category_questions.items():
        values = [
            question_id,
            category,
            question["en"],
            question["fr"],
            question.get("source", "")
        ]

        # Escape quotes and special characters while preserving Unicode.
        escaped = [
            json.dumps(value, ensure_ascii=False)
            for value in values
        ]

        lines.append("    {" + ", ".join(escaped) + "},")

# Calculate the question count at compile time.
lines.append("};")
lines.append("")
lines.append(
    "static constexpr size_t QUESTION_COUNT = "
    "sizeof(QUESTIONS) / sizeof(QUESTIONS[0]);"
)

# Define the category structure with bilingual display names.
lines.extend([
    "",
    "struct Category {",
    "    const char *key;",
    "    const char *en;",
    "    const char *fr;",
    "};",
    "",
    "static const Category CATEGORIES[] = {"
])

# Keep "All" at index 0, as expected by the debate engine.
for category in ["All"] + list(questions.keys()):
    values = [
        category,
        translations[category]["en"],
        translations[category]["fr"]
    ]

    escaped = [
        json.dumps(value, ensure_ascii=False)
        for value in values
    ]

    lines.append("    {" + ", ".join(escaped) + "},")

# Calculate the category count at compile time.
lines.append("};")
lines.append("")
lines.append(
    "static constexpr size_t CATEGORY_COUNT = "
    "sizeof(CATEGORIES) / sizeof(CATEGORIES[0]);"
)

# Write the generated header using UTF-8 encoding.
OUTPUT.write_text("\n".join(lines) + "\n", encoding="utf-8")

# Display a generation summary.
print(f"Generated: {OUTPUT.name}")
print(f"Questions: {sum(len(q) for q in questions.values())}")
print(f"Categories: {len(questions)}")