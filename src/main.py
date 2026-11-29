import random
import json

# Load the question bank from the JSON file
with open("data/questions.json", "r") as file:
    questions = json.load(file)

# Keep track of previously displayed questions
used_questions = set()
last_questions = {}


def get_category_questions(category):
    # Collect all questions matching the selected category
    if category == "All":
        category_questions = []

        for question_list in questions.values():
            category_questions.extend(question_list)
    else:
        category_questions = questions[category]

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


def get_question_category(selected_question):
    # Find the category of the selected question when using All
    for category, question_list in questions.items():
        if selected_question in question_list:
            return category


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
        last_questions[category] = selected_question

    return selected_question


# Main interaction loop
while True:
    print("\nAvailable categories:")
    print("All")

    for category in questions:
        print(category)

    command = input("\nChoose a category or 'q' to quit: ")

    # Exit the program
    if command == "q":
        break

    # Validate the selected category before generating a question
    if command == "All" or command in questions:
        print(generate_question(command))
    else:
        print("Invalid category")