#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <functional>
#include <algorithm>
#include <stdexcept>

// --- DATASET ---
// This is our data. It is like a small table with 4 rows.
// We use this to test our program quickly.
struct MediaRecord {
    std::string type;
    std::string title;
    std::string creator;
    int duration;
    std::string genre;
    int episode_number;
    int chapters;
};

std::vector<MediaRecord> MEDIA_DATA = {
    {"song", "Bohemian Rhapsody", "Queen", 354, "Rock", 0, 0},
    {"song", "Blinding Lights", "The Weeknd", 200, "Pop", 0, 0},
    {"podcast", "Lex Fridman #400", "Lex Fridman", 7200, "", 400, 0},
    {"audiobook", "Clean Code", "Robert Martin", 25200, "", 0, 17}
};


// --- B4: OBSERVER PATTERN ---
// The EventBus sends messages. 
// When something happens (like adding a new song), it tells everyone who is listening.

class EventBus {
private:
    // A list of people waiting for messages.
    std::map<std::string, std::vector<std::function<void(std::string)>>> subscribers;
public:
    // Add someone to the waiting list.
    void subscribe(std::string event_name, std::function<void(std::string)> callback) {
        subscribers[event_name].push_back(callback);
    }

    // Send the message to everyone in the list.
    void publish(std::string event_name, std::string payload) {
        for (auto& callback : subscribers[event_name]) {
            callback(payload);
        }
    }
};


// --- B1: OOP HIERARCHY (Inheritance) ---
// MediaItem is the parent class. Every media is a MediaItem.
// It has basic rules: title, creator, and time (duration).
class MediaItem {
protected:
    std::string title;
    std::string creator;
    int duration;

public:
    // This creates the item and checks if the information is correct.
    MediaItem(std::string t, std::string c, int d) : title(t), creator(c), duration(d) {
        if (title.empty() || creator.empty()) {
            throw std::invalid_argument("Title or creator cannot be empty."); // Error!
        }
        if (duration <= 0) {
            throw std::invalid_argument("Duration must be more than 0."); // Error!
        }
    }

    virtual ~MediaItem() = default;

    // These are empty functions. Child classes must write them.
    virtual void describe() const = 0;
    virtual std::string getType() const = 0;

    // Get information safely (Encapsulation)
    std::string getTitle() const { return title; }
    int getDuration() const { return duration; }
};

// Song is a child of MediaItem. It gets all rules from the parent.
// It also has its own variable: genre (like Pop or Rock).
class Song : public MediaItem {
private:
    std::string genre;
public:
    Song(std::string t, std::string c, int d, std::string g) : MediaItem(t, c, d), genre(g) {}

    // Print details about the song.
    void describe() const override {
        std::cout << "Song: " << title << " by " << creator << " [" << genre << "] (" << duration << "s)\n";
    }

    std::string getType() const override { return "Song"; }
};

// Podcast is also a child of MediaItem.
class Podcast : public MediaItem {
private:
    int episode_number;
public:
    Podcast(std::string t, std::string c, int d, int ep) : MediaItem(t, c, d), episode_number(ep) {}

    void describe() const override {
        std::cout << "Podcast: " << title << " by " << creator << " (Ep: " << episode_number << ", " << duration << "s)\n";
    }

    std::string getType() const override { return "Podcast"; }
};

// Audiobook is another child of MediaItem.
class Audiobook : public MediaItem {
private:
    int chapters;
public:
    Audiobook(std::string t, std::string c, int d, int ch) : MediaItem(t, c, d), chapters(ch) {}

    void describe() const override {
        std::cout << "Audiobook: " << title << " by " << creator << " (" << chapters << " chapters, " << duration << "s)\n";
    }

    std::string getType() const override { return "Audiobook"; }
};



// --- B5: STRATEGY PATTERN ---
// This pattern decides HOW to sort the items.
// We can easily change the sorting rule without breaking the code.
class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sortItems(std::vector<std::shared_ptr<MediaItem>>& items) = 0;
};

// This rule sorts items by their names (A to Z).
class SortByTitle : public SortStrategy {
public:
    void sortItems(std::vector<std::shared_ptr<MediaItem>>& items) override {
        std::sort(items.begin(), items.end(), [](std::shared_ptr<MediaItem> a, std::shared_ptr<MediaItem> b) {
            return a->getTitle() < b->getTitle();
        });
    }
};

// This rule sorts items by their time (Short to Long).
class SortByDuration : public SortStrategy {
public:
    void sortItems(std::vector<std::shared_ptr<MediaItem>>& items) override {
        std::sort(items.begin(), items.end(), [](std::shared_ptr<MediaItem> a, std::shared_ptr<MediaItem> b) {
            return a->getDuration() < b->getDuration();
        });
    }
};


// --- B2: COMPOSITION ---
// A Playlist is a box that holds many media items together.
class Playlist {
private:
    std::string name;
    std::vector<std::shared_ptr<MediaItem>> items; // The list of media
    EventBus* eventBus; // The radio to send messages
    std::shared_ptr<SortStrategy> sortStrategy; // The rule for sorting

public:
    Playlist(std::string n, EventBus* bus = nullptr) : name(n), eventBus(bus) {}

    // Add a new song/podcast to the list.
    void addItem(std::shared_ptr<MediaItem> item) {
        items.push_back(item);
        
        // If we have a radio (eventBus), tell everyone a new item is added.
        if (eventBus != nullptr) {
            eventBus->publish("item_added", item->getTitle());
        }
    }

    // Calculate total time of all items.
    int totalDuration() const {
        int total = 0;
        for (auto& item : items) {
            total += item->getDuration();
        }
        return total;
    }

    // Count how many items are in the playlist.
    int getLength() const {
        return items.size();
    }

    std::string getName() const { return name; }

    // Choose how to sort the list (by title or duration).
    void setSortStrategy(std::shared_ptr<SortStrategy> s) {
        sortStrategy = s;
    }

    // Return a sorted copy of the list. The original list does not change.
    std::vector<std::shared_ptr<MediaItem>> itemsSorted() {
        std::vector<std::shared_ptr<MediaItem>> copyItems = items;
        if (sortStrategy) {
            sortStrategy->sortItems(copyItems);
        }
        return copyItems;
    }
};

// A Library holds many playlists inside it.
class Library {
private:
    std::map<std::string, Playlist> playlists;

public:
    // Add a playlist to the library.
    void addPlaylist(const Playlist& playlist) {
        playlists.insert({playlist.getName(), playlist});
    }

    // Print total count and total time of everything in the library.
    void statistics() const {
        int total_items = 0;
        int total_duration = 0;
        for (auto const& pair : playlists) {
            total_items += pair.second.getLength();
            total_duration += pair.second.totalDuration();
        }
        std::cout << "{'total_items': " << total_items << ", 'total_duration': " << total_duration << "}\n";
    }
};

// --- B3: FACTORY METHOD ---
// This function looks at the word ("song", "podcast").
// Then, it builds the correct object for us. It is like a factory.
std::vector<std::shared_ptr<MediaItem>> load_items(const std::vector<MediaRecord>& data) {
    std::vector<std::shared_ptr<MediaItem>> loaded_items;
    
    for (auto& record : data) {
        if (record.type == "song") {
            loaded_items.push_back(std::make_shared<Song>(record.title, record.creator, record.duration, record.genre));
        } else if (record.type == "podcast") {
            loaded_items.push_back(std::make_shared<Podcast>(record.title, record.creator, record.duration, record.episode_number));
        } else if (record.type == "audiobook") {
            loaded_items.push_back(std::make_shared<Audiobook>(record.title, record.creator, record.duration, record.chapters));
        } else {
            throw std::invalid_argument("Unknown media type.");
        }
    }
    return loaded_items;
}

// --- B6: TEMPLATE METHOD ---
// This class creates a text document (CSV file).
// It gives the basic steps to write the file.
class CatalogExporter {
public:
    virtual ~CatalogExporter() = default;
    
    // Step 1: Write Header. Step 2: Write Rows.
    void exportCatalog(const std::vector<std::shared_ptr<MediaItem>>& items) {
        std::cout << formatHeader();
        std::cout << formatRows(items);
    }

protected:
    virtual std::string formatHeader() const = 0;
    virtual std::string formatRows(const std::vector<std::shared_ptr<MediaItem>>& items) const = 0;
};

// This class fills the basic steps for a CSV file.
class CsvCatalogExporter : public CatalogExporter {
protected:
    std::string formatHeader() const override {
        return "type,title,duration\n";
    }

    std::string formatRows(const std::vector<std::shared_ptr<MediaItem>>& items) const override {
        std::string rows = "";
        for (auto& item : items) {
            rows += item->getType() + "," + item->getTitle() + "," + std::to_string(item->getDuration()) + "\n";
        }
        return rows;
    }
};
// --- B6: FACADE ---
// This function hides all the hard parts from the user.
// We just call this ONE function, and it runs everything step by step.
void run_media_hub() {
    // Step 1: Load the data from the small table (Factory).
    auto items = load_items(MEDIA_DATA);

    // Test Polymorphism: Print all items without checking their exact type.
    for (auto& item : items) {
        item->describe();
    }

    // Step 2: Set up the radio (EventBus) and a notebook (log).
    EventBus bus;
    std::vector<std::string> log;
    
    // Tell the notebook to write down any new song name.
    bus.subscribe("item_added", [&log](std::string title) {
        log.push_back("added:" + title);
    });

    // Step 3: Create a Playlist and a Library (Composition).
    Playlist myPlaylist("Favorites", &bus);
    for (auto& item : items) {
        myPlaylist.addItem(item); // Add items to playlist
    }

    Library myLibrary;
    myLibrary.addPlaylist(myPlaylist); // Add playlist to library

    // Step 4: Show the total count and time.
    myLibrary.statistics();

    // Print the notes from our notebook (Observer result).
    std::cout << "[";
    for (size_t i = 0; i < log.size(); ++i) {
        std::cout << "'" << log[i] << "'";
        if (i != log.size() - 1) std::cout << ", ";
    }
    std::cout << "]\n";

    // Step 5: Test sorting by name (Strategy).
    myPlaylist.setSortStrategy(std::make_shared<SortByTitle>());
    auto sorted = myPlaylist.itemsSorted();
    std::cout << "Sorted: ";
    for (size_t i = 0; i < sorted.size(); ++i) {
        std::cout << sorted[i]->getTitle();
        if (i != sorted.size() - 1) std::cout << " | ";
    }
    std::cout << "\n";

    // Step 6: Create the CSV text document (Template Method).
    CsvCatalogExporter exporter;
    exporter.exportCatalog(items);
}

// This is where the program starts.
int main() {
    run_media_hub(); // Call the Facade function.
    return 0;
}