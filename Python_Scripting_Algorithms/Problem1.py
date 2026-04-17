

# Helper function to format the text inside the card
def format_line(text):

    # If the text is too long we shorten it
    if len(text) > 46:

        text = text[:43] + "..."


    # centering the text and adding borders
    return f"*{text.center(46).center(48)}*"





# Function to generate the ASCII invites
def generate_invites(guest_list, event_details):

    # Making a dictionary to store the final invites
    invites = {}



    # Getting the event details
    date = event_details.get('Date', '')

    venue = event_details.get('Venue', '')

    schedule = event_details.get('Schedule', '')



    # The border strings for my own convinience
    top_bottom_border = "*" * 50

    empty_line = "*" + " " * 48 + "*"



    # looping through the guests
    for guest in guest_list:

        # getting guest details
        name = guest.get('Name', '')

        affiliation = guest.get('Affiliation', '')

        email = guest.get('Email', '')



        # Building the card line by line
        card_lines = [
            top_bottom_border,
            format_line("Saraswati Puja Invitation"),
            format_line("Utkal Parishad, IIT Kanpur"),
            empty_line,
            empty_line,
            format_line(f"Dear {name},"),
            format_line(affiliation),
            empty_line,
            format_line(f"Date: {date}"),
            format_line(f"Venue: {venue}"),
            empty_line,
            format_line(f"Schedule: {schedule}"),
            top_bottom_border
        ]



        # Joining the list into a single string with new lines
        invites[email] = "\n".join(card_lines)



    # returning the final dictionary
    return invites



