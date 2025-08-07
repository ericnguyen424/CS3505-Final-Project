/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the University of Utah.
 * Last updated -> 04/25/2025
 *
 * rootManager.h contains the RootManager class, which handles the storage and retrieval of Latin root words
 * and their associated information across different difficulty levels.
 */
#ifndef ROOTMANAGER_H
#define ROOTMANAGER_H

#include <QString>
#include <QVector>
#include <QMap>
#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "root.h"

class RootManager
{
public:
    /**
     * @brief Enum representing difficulty levels
     */
    enum Difficulty { Easy = 0, Medium = 1, Hard = 2 };

    /**
     * @brief Default constructor for RootManager
     * Creates a new RootManager instance and initializes the root word collection
     */
    RootManager();

    /**
     * @brief Constructor that specifies the data file to load
     * @param dataFilePath Path to the JSON file containing root data
     */
    RootManager(const QString& dataFilePath);

    /**
     * @brief Get the current Root object
     * @return Reference to the current Root object
     */
    const Root& getCurrentRoot() const;

    /**
     * @brief Get the current root word string
     * @return The string form of current root word
     */
    QString getCurrentRootWord() const;

    /**
     * @brief Get list of all root words for the current difficulty level
     * @return QVector of root word strings
     */
    QVector<QString> getRootWordsForLevel() const;

    /**
     * @brief Get the definition of the current root
     * @return Definition string
     */
    QString getCurrentDefinition() const;

    /**
     * @brief Get the description of the current root
     * @return Description string
     */
    QString getCurrentDescription() const;


    /**
     * @brief Get words that contain the current root
     * @return Vector of related words
     */
    QVector<QString> getCurrentRelatedWords() const;

    /**
     * @brief Get the challenge word for the current root
     * @return Challenge word string
     */
    QString getCurrentChallengeWord() const;

    /**
     * @brief Get the definition of the current challenge word
     * @return Challenge word definition string
     */
    QString getCurrentChallengeDefinition() const;

    /**
     * @brief Get the component parts of the current challenge word
     * @return QVector of strings representing word parts
     */
    QVector<QString> getChallengeWordParts() const;

    /**
     * @brief Navigate to the next root
     */
    void nextRoot();

    /**
     * @brief Navigate to the previous root
     */
    void previousRoot();

    /**
     * @brief Set the difficulty level
     * @param level The desired difficulty level
     */
    void setLevel(Difficulty level);

    /**
     * @brief Set the current root index directly
     * @param index The new index
     */
    void setCurrentIndex(int index);

    /**
     * @brief Get the current root index
     * @return Integer of current index
     */
    int getCurrentIndex() const;

    /**
     * @brief Get the current difficulty level
     * @return The current difficulty
     */
    Difficulty getCurrentLevel() const;

    /**
     * @brief Get the number of roots in the current difficulty level
     * @return The number of roots
     */
    int getCurrentLevelSize() const;

private:
    QMap<Difficulty, QVector<Root>> levels;
    int currentIndex;
    Difficulty currentLevel;
    QString dataFile;

    /**
     * @brief Load root data from a JSON file
     * @param filePath Path to the JSON file
     * @return Whether loading was successful
     */
    bool loadRootsFromFile(const QString& filePath);

    /**
     * @brief Initialize with hardcoded data as a fallback
     */
    void initializeDefaultRoots();

    /**
     * @brief Convert a string difficulty level to enum
     * @param levelName The level name as string
     * @return The corresponding Difficulty enum value
     */
    Difficulty stringToDifficulty(const QString& levelName) const;
};

#endif // ROOTMANAGER_H
