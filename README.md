# Media Library Hub

## What the Program Does
This program is a small Media Library Hub. It helps users manage different media files like songs, podcasts, and audiobooks. The program uses Object-Oriented Programming (OOP) rules and Design Patterns to keep the code clean. You can add media to playlists, check library statistics, sort items by title or time, and save the catalog as a CSV text. Everything works smoothly in one file.

## How to Run
First, you need to compile the C++ file. Open your terminal and write:
`g++ media_library.cpp -o media_library`

After compiling, you can run the program:
`./media_library`

## OOP Example
I used **Inheritance** in this code. There is a parent class called `MediaItem`. The `Song`, `Podcast`, and `Audiobook` classes inherit from `MediaItem`. They all share basic variables like title and duration, but they implement the `describe()` method differently.

## Pattern Example
I used the **Observer Pattern** with the `EventBus` class. When a user adds a new media item to the `Playlist`, the playlist publishes an "item_added" event. The `log` list subscribes to this event and records the name automatically.

## Sample Output

Song: Bohemian Rhapsody by Queen [Rock] (354s)
Song: Blinding Lights by The Weeknd [Pop] (200s)
Podcast: Lex Fridman #400 by Lex Fridman (Ep: 400, 7200s)
Audiobook: Clean Code by Robert Martin (17 chapters, 25200s)
{'total_items': 4, 'total_duration': 32954}
['added:Bohemian Rhapsody', 'added:Blinding Lights', 'added:Lex Fridman #400', 'added:Clean Code']
Sorted: Blinding Lights | Bohemian Rhapsody | Clean Code | Lex Fridman #400
type,title,duration
Song,Bohemian Rhapsody,354
Song,Blinding Lights,200
Podcast,Lex Fridman #400,7200
Audiobook,Clean Code,25200