#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>


DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist), library() {}

//destructor
DJLibraryService::~DJLibraryService() {
    for (AudioTrack* at : library) {
        delete at;
    }
    library.clear();
}
/**
 * @brief Load a playlist from track indices referencing the library
 * @param library_tracks Vector of track info from config
 */
void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) {
    //std::cout << "[INFO] Building track library from config..." << std::endl;
    size_t count_tracks = 0;
     for (AudioTrack* at : library) { //clean old treks in libary
        delete at;
    }
    library.clear();

    for (const auto& track_info : library_tracks) {
        AudioTrack* track = nullptr; // instance of mp3/wav
        if (track_info.type == "MP3") {
            // mp3 has: bitrate, has_tags that are unique
            track = new MP3Track(track_info.title,track_info.artists,track_info.duration_seconds,track_info.bpm,track_info.extra_param1,  // bitrate
            track_info.extra_param2 != 0  // has_tags 
            );
        }
        else if (track_info.type == "WAV") 
        {
            // wav has sample_rate, bit_depth that are unique
            track = new WAVTrack(
                track_info.title,
                track_info.artists,
                track_info.duration_seconds,
                track_info.bpm,
                track_info.extra_param1,  // sample_rate
                track_info.extra_param2   // bit_depth
            );
        }
        if (track != nullptr) {
            library.push_back(track);
            count_tracks++;
        }
    }
    std::cout << "[INFO] Track library built: " << count_tracks << " tracks loaded" << std::endl;
}

/**
 * @brief Display the current state of the DJ library playlist
 * 
 */
void DJLibraryService::displayLibrary() const {
    std::cout << "=== DJ Library Playlist: " 
              << playlist.get_name() << " ===" << std::endl;

    if (playlist.is_empty()) {
        std::cout << "[INFO] Playlist is empty.\n";
        return;
    }

    // Let Playlist handle printing all track info
    playlist.display();

    std::cout << "Total duration: " << playlist.get_total_duration() << " seconds" << std::endl;
}

/**
 * @brief Get a reference to the current playlist
 * 
 * @return Playlist& 
 */
Playlist& DJLibraryService::getPlaylist() {
    // Your implementation here
    return playlist;
}

/**
 * TODO: Implement findTrack method
 * 
 * HINT: Leverage Playlist's find_track method
 */
AudioTrack* DJLibraryService::findTrack(const std::string& track_title) {
    // Your implementation here
    return playlist.find_track(track_title); // Placeholder
}

void DJLibraryService::loadPlaylistFromIndices(const std::string& playlist_name, const std::vector<int>& track_indices) {
    // Your implementation here
    std::cout << "[INFO] Loading playlist: " << playlist_name << std::endl;

    Playlist new_playlist(playlist_name);
    size_t count = 0;
    for (size_t index : track_indices) {

        size_t libary_size = library.size();
        if (index < 1 || index > libary_size) { //0-Based
            std::cout << "[WARNING] Invalid track index: " << index << std::endl;
            continue; //skip this indice
        }

        AudioTrack* curr_track = library[index - 1];
        PointerWrapper<AudioTrack> curr_track_ptr = curr_track->clone();

         // Check if clone nullptr
        if (curr_track_ptr.get() == nullptr) {
            std::cout << "[ERROR] Failed to clone track at index: " << index << std::endl;
            continue; //skip
        }

        curr_track_ptr->load();
        curr_track_ptr->analyze_beatgrid();

        new_playlist.add_track(curr_track_ptr.release());  
        count++;      
    }
    playlist = std::move(new_playlist); //added move assignment to playlist 

    std::cout << "[INFO] Playlist loaded: " << playlist_name << " (" << count << " tracks)" << std::endl;
}
/**
 * TODO: Implement getTrackTitles method
 * @return Vector of track titles in the playlist
 */
std::vector<std::string> DJLibraryService::getTrackTitles() const {
    // Your implementation here
    std::vector<std::string> tracks_titles;
    std::vector<AudioTrack*> playlist_tracks = playlist.getTracks();
    for (const AudioTrack* at : playlist_tracks) {
        tracks_titles.push_back(at->get_title());
    }

    return tracks_titles; // Placeholder
}
