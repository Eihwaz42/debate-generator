import random
import json

# Load the question bank from the JSON file
with open("data/questions.json", "r") as file:
    questions = json.load(file)

# Load the interface translations
with open("data/translations.json", "r") as file:
    translations = json.load(file)

# Keep track of previously displayed questions
used_questions = set()
last_questions = {}

# Supported languages
languages = {
    "en": "English",
    "fr": "Français"
}

def get_category_questions(category):
    # Collect all questions matching the selected category
    if category == "All":
        category_questions = []

        for question_dict in questions.values():
            category_questions.extend(question_dict.keys())
    else:
        category_questions = list(questions[category].keys())

    return category_questions


def get_unused_questions(category_questions):
    # Filter out questions that have already been displayed
    unused_questions = []
    
    for question in category_questions:
        if question not in used_questions:
            unused_questions.append(question)

    return unused_questions


def reset_category_history(category_questions):
    # Remove category questions from the history
    for question in category_questions:
        used_questions.discard(question)


def get_question_category(question_id):
    # Find the category of the selected question when using All
    for category, question_dict in questions.items():
        if question_id in question_dict:
            return category


def get_category_key(command):
    # Handle the All option
    if command == translations["All"][language]:
        return "All"

    # Find the matching category
    for category in questions:
        if command == translations[category][language]:
            return category
    return None


def generate_question(category):
    category_questions = get_category_questions(category)

    unused_questions = get_unused_questions(category_questions)

    last_question = last_questions.get(category)

    # Reset the category history when all its questions have been used
    if not unused_questions:
        reset_category_history(category_questions)
        unused_questions = category_questions.copy()

    # Prevent immediate question repetition
    if last_question in unused_questions and len(unused_questions) > 1:
        unused_questions.remove(last_question)

    # Randomly select a question and add it to the history
    selected_question = random.choice(unused_questions)
    used_questions.add(selected_question)

    last_questions["All"] = selected_question

    if category == "All":
        original_category = get_question_category(selected_question)
        last_questions[original_category] = selected_question
    else:
        original_category = category
        last_questions[category] = selected_question

    return questions[original_category][selected_question][language]


# Display available languages
print("Available languages:")

for code, name in languages.items():
    print(code, "-", name)

# Select and validate the language
language = input("\nChoose your language: ")

while language not in languages:
    print("Invalid language")
    language = input("Choose your language: ")

# Main interaction loop
while True:
    print("\n" + translations["available_categories"][language])
    print(translations["All"][language])

    for category in questions:
        print(translations[category][language])

    command = input("\n" + translations["choose_category"][language])

    # Exit the program
    if command == "q":
        break

    # Convert the user input into an internal category key
    category_key = get_category_key(command)

    # Validate the selected category before generating a question
    if category_key is not None:
        print(generate_question(category_key))
    else:
        print(translations["invalid_category"][language])