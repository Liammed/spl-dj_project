#include "Playlist.h"
#include "AudioTrack.h"
#include <iostream>
#include <algorithm>
Playlist::Playlist(const std::string& name) 
    : head(nullptr), playlist_name(name), track_count(0) {
    std::cout << "Created playlist: " << name << std::endl;
}
// TODO: Fix memory leaks!
// Students must fix this in Phase 1
Playlist::~Playlist() {
    PlaylistNode* current = head;
    while (current != nullptr) {
       PlaylistNode* next = current->next;
       delete (current->track);
       delete current;
       current = next;
    }
    head = nullptr;
}

//ADDED RULE OF 5 - Copy Constructor
Playlist::Playlist(const Playlist& other) 
    : head(nullptr), playlist_name(other.playlist_name), track_count(0) {
    if (other.head == nullptr) { // if other is empty
        return; 
    }

    PlaylistNode* source_current = other.head;
    PlaylistNode* my_tail = nullptr;

    while (source_current != nullptr) {
        PointerWrapper<AudioTrack> cloned_wrapper = source_current->track->clone();
        
        // If clone failed, skip this track
        if (cloned_wrapper.get() == nullptr) { 
             source_current = source_current->next;
             continue;
        }
        // Create new node
        PlaylistNode* new_node = new PlaylistNode(cloned_wrapper.release());
        
        if (head == nullptr) {  //first node
            head = new_node;
            my_tail = new_node;
        } else { 
            my_tail->next = new_node;
            my_tail = new_node;
        }     
        track_count++; // Increment our own counter
        source_current = source_current->next;
    }
}
//ADDED RULE OF 5 - Assignment Operator
Playlist& Playlist::operator=(const Playlist& other) {
        if (this == &other) { //self-assignment is not allowed
        return *this;
    }

    // Clean up existing data
    PlaylistNode* current = head;
    while (current != nullptr) {
        PlaylistNode* next = current->next;
        delete current->track; 
        delete current;        
        current = next;
    }
    head = nullptr;
    track_count = 0;
    //deep copy
    playlist_name = other.playlist_name;
    if (other.head == nullptr) { //if other is empty
        return *this;
    }

    PlaylistNode* source_current = other.head;
    PlaylistNode* my_tail = nullptr;

    while (source_current != nullptr) {
        PointerWrapper<AudioTrack> cloned_wrapper = source_current->track->clone();
        
        if (cloned_wrapper.get() != nullptr) {
            PlaylistNode* new_node = new PlaylistNode(cloned_wrapper.release());
            if (head == nullptr) { //if first node
                head = new_node;
                my_tail = new_node;
            } else {
                my_tail->next = new_node;
                my_tail = new_node;
            }
            track_count++;
        }
        source_current = source_current->next;
    }
    return *this;
}
//ADDED RULE OF 5 - Copy Move Constructor
Playlist::Playlist(Playlist&& other) noexcept 
    : head(other.head), 
      playlist_name(std::move(other.playlist_name)), 
      track_count(other.track_count) {
    
    // Maintain other
    other.head = nullptr;
    other.track_count = 0;
}
//ADDED RULE OF 5 - Assignment Move Operator
Playlist& Playlist::operator=(Playlist&& other) noexcept {
    if (this != &other) { //not self-assignment
        //clean current data
        PlaylistNode* current = head;
        while (current != nullptr) {
            PlaylistNode* next = current->next;
            delete current->track; 
            delete current;
            current = next;
        }
        this->head = other.head; //steals data from other
        // Maintain other
        other.head = nullptr;
        other.track_count = 0;
    }
    return *this;
}

void Playlist::add_track(AudioTrack* track) {
    if (!track) {
        std::cout << "[Error] Cannot add null track to playlist" << std::endl;
        return;
    }

    // Create new node - this allocates memory!
    PlaylistNode* new_node = new PlaylistNode(track);

    // Add to front of list
    new_node->next = head;
    head = new_node;
    track_count++;

    std::cout << "Added '" << track->get_title() << "' to playlist '" 
              << playlist_name << "'" << std::endl;
}

void Playlist::remove_track(const std::string& title) {
    PlaylistNode* current = head;
    PlaylistNode* prev = nullptr;

    // Find the track to remove
    while (current && current->track->get_title() != title) {
        prev = current;
        current = current->next;
    }

    if (current) {
        // Remove from linked list
        if (prev) {
            prev->next = current->next;
        } else {
            head = current->next;
        }
        //deletes the current node from meomory and it's track
        delete current->track;
        delete current;
        track_count--;
        std::cout << "Removed '" << title << "' from playlist" << std::endl;

    } else {
        std::cout << "Track '" << title << "' not found in playlist" << std::endl;
    }
}

void Playlist::display() const {
    std::cout << "\n=== Playlist: " << playlist_name << " ===" << std::endl;
    std::cout << "Track count: " << track_count << std::endl;

    PlaylistNode* current = head;
    int index = 1;

    while (current) {
        std::vector<std::string> artists = current->track->get_artists();
        std::string artist_list;

        std::for_each(artists.begin(), artists.end(), [&](const std::string& artist) {
            if (!artist_list.empty()) {
                artist_list += ", ";
            }
            artist_list += artist;
        });

        AudioTrack* track = current->track;
        std::cout << index << ". " << track->get_title() 
                  << " by " << artist_list
                  << " (" << track->get_duration() << "s, " 
                  << track->get_bpm() << " BPM)" << std::endl;
        current = current->next;
        index++;
    }

    if (track_count == 0) {
        std::cout << "(Empty playlist)" << std::endl;
    }
    std::cout << "========================\n" << std::endl;
}

AudioTrack* Playlist::find_track(const std::string& title) const {
    PlaylistNode* current = head;

    while (current) {
        if (current->track->get_title() == title) {
            return current->track;
        }
        current = current->next;
    }

    return nullptr;
}

int Playlist::get_total_duration() const {
    int total = 0;
    PlaylistNode* current = head;

    while (current) {
        total += current->track->get_duration();
        current = current->next;
    }

    return total;
}

std::vector<AudioTrack*> Playlist::getTracks() const {
    std::vector<AudioTrack*> tracks;
    PlaylistNode* current = head;
    while (current) {
        if (current->track)
            tracks.push_back(current->track);
        current = current->next;
    }
    return tracks;
}