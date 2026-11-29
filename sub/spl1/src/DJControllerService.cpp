#include "DJControllerService.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>

DJControllerService::DJControllerService(size_t cache_size)
    : cache(cache_size) {}
/**
 * TODO: Implement loadTrackToCache method
 */
int DJControllerService::loadTrackToCache(AudioTrack& track) {
    if (cache.contains(track.get_title())) { //HIT
        cache.get(track.get_title()); //to refresh MRU status 
        // An Angel found in cache. Refreshing MRU state.
        //std::cout << "[Cache HIT] " << track.get_title() << " found in cache. Refreshing MRU state."<< std::endl;
        return 1;
    }
    //MISS 
    //std::cout << "[Cache MISS] Cloning track into cache: " << track.get_title()<< std::endl;

    PointerWrapper<AudioTrack> track_ptr_wrapper = track.clone();
    if (track_ptr_wrapper.get() == nullptr) {
        std::cout << "Error: Track cloning failed for [DJControllerService]" << std::endl;
        return 0;
    }
    track_ptr_wrapper->load();
    track_ptr_wrapper->analyze_beatgrid(); 

    //std::cout << "[Cache INSERT] Added '"<< track.get_title() <<"' to cache." << std::endl;
    bool evicted = cache.put(std::move(track_ptr_wrapper));
    
    if (evicted ==true) {
        //std::cout << "[Cache EVICTION] An item was evicted to make space." << std::endl;
        return -1;
    }
    return 0; // Placeholder
}

void DJControllerService::set_cache_size(size_t new_size) {
    cache.set_capacity(new_size);
}
//implemented
void DJControllerService::displayCacheStatus() const {
    std::cout << "\n=== Cache Status ===\n";
    cache.displayStatus();
    std::cout << "====================\n";
}

/**
 * TODO: Implement getTrackFromCache method
 */
AudioTrack* DJControllerService::getTrackFromCache(const std::string& track_title) {
    // Your implementation here
    return cache.get(track_title); // Placeholder
}
