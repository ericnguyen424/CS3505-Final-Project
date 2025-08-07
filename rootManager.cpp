/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the University of Utah.
 * Last updated -> 04/21/2025
 *
 * rootManager.cpp contains the RootManager implementation which manages collections of Latin root words
 * across different difficulty levels (Easy, Medium, Hard) and provides access to their properties
 */

#include "rootManager.h"

RootManager::RootManager()
    : currentIndex(0), currentLevel(Easy), dataFile(":/resources/roots.json")
{
    qDebug() << "Constructor for root manager";
    if (!loadRootsFromFile(dataFile)) {
        qDebug() << "Failed to load roots from file, using default values";
        initializeDefaultRoots();
    }
}

RootManager::RootManager(const QString& dataFilePath)
    : currentIndex(0), currentLevel(Easy), dataFile(dataFilePath)
{
    qDebug() << "Constructor for root manager with custom data file";
    if (!loadRootsFromFile(dataFile)) {
        qDebug() << "Failed to load roots from file, using default values";
        initializeDefaultRoots();
    }
}

bool RootManager::loadRootsFromFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Could not open file" << filePath;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument document = QJsonDocument::fromJson(data);
    if (document.isNull())
    {
        qDebug() << "Failed to parse JSON";
        return false;
    }

    if (!document.isObject())
    {
        qDebug() << "JSON is not an object";
        return false;
    }

    QJsonObject rootObject = document.object();
    QStringList levelKeys = {"easy", "medium", "hard"};

    for (const QString& levelKey : levelKeys)
    {
        if (!rootObject.contains(levelKey) || !rootObject[levelKey].isArray())
        {
            qDebug() << "JSON missing or invalid" << levelKey << "array";
            continue;
        }

        QJsonArray levelArray = rootObject[levelKey].toArray();
        QVector<Root> rootsForLevel;

        for (const QJsonValue& value : levelArray)
        {
            if (!value.isObject()) {
                continue;
            }

            QJsonObject rootObj = value.toObject();

            // Extract the basic root properties
            QString rootWord = rootObj["rootWord"].toString();
            QString definition = rootObj["definition"].toString();
            QString description = rootObj["description"].toString();
            QString challengeWord = rootObj["challengeWord"].toString();
            QString challengeDefinition = rootObj["challengeDefinition"].toString();

            // Extract the arrays
            QVector<QString> words;
            QVector<QString> challengeWordParts;

            QJsonArray wordsArray = rootObj["words"].toArray();
            for (const QJsonValue& word : wordsArray)
            {
                words.append(word.toString());
            }

            QJsonArray partsArray = rootObj["challengeWordParts"].toArray();
            for (const QJsonValue& part : partsArray) {
                challengeWordParts.append(part.toString());
            }

            // Create and add the root
            rootsForLevel.append(Root(
                rootWord,
                definition,
                description,
                words,
                challengeWord,
                challengeDefinition,
                challengeWordParts
                ));
        }

        // Add the roots to the appropriate difficulty level
        levels[stringToDifficulty(levelKey)] = rootsForLevel;
    }

    return true;
}

RootManager::Difficulty RootManager::stringToDifficulty(const QString& levelName) const
{
    if (levelName.toLower() == "easy") return Easy;
    if (levelName.toLower() == "medium") return Medium;
    if (levelName.toLower() == "hard") return Hard;
    return Easy; // Default to Easy if invalid
}

void RootManager::initializeDefaultRoots()
{
    // Create a few default roots in case file loading fails
    QVector<Root> easyRoots;
    easyRoots.append(Root(
        "bene",
        "Well, in the right way",
        "TESTING DESCRIPTION, CHANGE ME LATER!",
        {"benefit", "benevolent", "benediction"},
        "beneficence",
        "the quality or state of doing or producing good",
        {"fic", "volent", "dict"}
        ));

    levels[Easy] = easyRoots;
    levels[Medium] = QVector<Root>();
    levels[Hard] = QVector<Root>();
}

const Root& RootManager::getCurrentRoot() const
{
    return levels.value(currentLevel).at(currentIndex);
}

QString RootManager::getCurrentRootWord() const
{
    return getCurrentRoot().getRootWord();
}

QVector<QString> RootManager::getRootWordsForLevel() const
{
    QVector<QString> rootWords;
    const QVector<Root>& levelRoots = levels.value(currentLevel);

    for (const Root& root : levelRoots) {
        rootWords.append(root.getRootWord());
    }

    return rootWords;
}

QString RootManager::getCurrentDefinition() const
{
    return getCurrentRoot().getDefinition();
}

QString RootManager::getCurrentDescription() const
{
    return getCurrentRoot().getDescription();
}

QVector<QString> RootManager::getCurrentRelatedWords() const
{
    return getCurrentRoot().getRelatedWords();
}

QString RootManager::getCurrentChallengeWord() const
{
    return getCurrentRoot().getChallengeWord();
}

QString RootManager::getCurrentChallengeDefinition() const
{
    return getCurrentRoot().getChallengeDefinition();
}

QVector<QString> RootManager::getChallengeWordParts() const
{
    return getCurrentRoot().getChallengeWordParts();
}

void RootManager::nextRoot()
{
    if (currentIndex + 1 < levels.value(currentLevel).size())
    {
        currentIndex++;
    }
}

void RootManager::previousRoot()
{
    if (currentIndex > 0) {
        currentIndex--;
    }
}

void RootManager::setLevel(Difficulty level)
{
    if (levels.contains(level)) {
        currentLevel = level;
        currentIndex = 0;
    }
}

void RootManager::setCurrentIndex(int index)
{
    if (index >= 0 && index < levels.value(currentLevel).size())
    {
        currentIndex = index;
    }
}

int RootManager::getCurrentIndex() const
{
    return currentIndex;
}

RootManager::Difficulty RootManager::getCurrentLevel() const
{
    return currentLevel;
}

int RootManager::getCurrentLevelSize() const
{
    return levels.value(currentLevel).size();
}
