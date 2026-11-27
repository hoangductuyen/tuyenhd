#pragma once

#include <string>
#include <vector>

// Defines shared state and the persistence/search contract for entity lists.
template <typename T>
class EntityList {
protected:
    bool hasLoadFromFile;
    bool hasChangeNotUpdated;
    std::vector<T> itemArr;

public:
    // Initializes an empty list with no loaded or unsaved data.
    EntityList()
        : hasLoadFromFile(false), hasChangeNotUpdated(false), itemArr() {}

    // Reports whether the list has been loaded from a file.
    bool isLoaded() const { return hasLoadFromFile; }
    // Reports whether the list contains changes not yet saved to disk.
    bool hasUnsavedChanges() const { return hasChangeNotUpdated; }

    // Loads the list from a delimited data file.
    virtual bool loadFromFile(const std::string& filename) = 0;
    // Saves the list to a delimited data file.
    virtual bool saveToFile(const std::string& filename) = 0;
    // Finds an entity by its identifier and returns its index or -1.
    virtual int searchID(const std::string& id) = 0;
    // Allows safe destruction through a base-class pointer.
    virtual ~EntityList() = default;
};
