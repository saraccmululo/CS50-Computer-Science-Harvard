import os

from cs50 import SQL
from flask import Flask, flash, jsonify, redirect, render_template, request, session

# Configure application
app = Flask(__name__)

# Ensure templates are auto-reloaded
app.config["TEMPLATES_AUTO_RELOAD"] = True

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///birthdays.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/", methods=["GET", "POST"])
def index():
    if request.method == "POST":  # user is submitting a form

        # TODO: Add the user's entry (name, month ,day) into the birthdays database
        # Use request.form.get to get the values from the input element
        name = request.form.get("friend")
        if not name:
            return redirect("/")
        month = request.form.get("month")
        if not month:
            return redirect("/")
        day = request.form.get("day")
        if not day:
            return redirect("/")
        # Use db.execute with ? placeholders to insert the values in the birthdays table.
        # Validate user input first. Check if value is None before inserting.

        db.execute("INSERT INTO birthdays (name, month, day) VALUES (?,?,?)", name, month, day)

        return redirect("/")

    else:  # user wants to visit the html page

        # TODO: Render birthday data on the screen.
        # Query the birthdays.db database for all birthdays and display on the screen as <table>.
        birthdays = db.execute("SELECT * FROM birthdays")
        # Pass all of that data to your index.html template.
        return render_template("index.html", birthdays=birthdays)


@app.route("/delete", methods=["POST"])
def delete():
    birthday_id = request.form["birthday_id"]
    db.execute("DELETE FROM birthdays WHERE id = ?", birthday_id)
    return redirect("/")
