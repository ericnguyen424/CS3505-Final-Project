/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the Unviersity of Utah.
 * Last updated -> 04/21/2025
 *
 * sandboxHandler.cpp contains the implementation of the SandboxHandler class which manages
 * a collection of root words and their relationships in a sandbox environment for language learning
 */

#include "sandboxHandler.h"

SandboxHandler::SandboxHandler()
{
    loadItems(":/resources/sandbox.json");
}


bool SandboxHandler::loadItems(const QString& filePath)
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
    QJsonObject rootsObject = rootObject["roots"].toObject();

    // Iterate through each root and its definition and add to sandbox
    for (auto it = rootsObject.begin(); it != rootsObject.end(); ++it) {
        QString root = it.key();
        QString definition = it.value().toString();
        addRoot(root, definition);
    }

    QJsonObject wordsObject = rootObject["words"].toObject();
    QStringList wordKeys = wordsObject.keys();

    // Loop through each word and add it to the list
    for (const QString &wordKey : wordKeys) {
        QJsonObject wordObj = wordsObject[wordKey].toObject();

        // Retrieve values
        QString word = wordKey;
        QString definition = wordObj["definition"].toString();
        QJsonArray rootsArray = wordObj["roots"].toArray();

        // Convert roots array to QStringList
        QStringList rootList;
        for (const QJsonValue &rootValue : rootsArray) {
            rootList.append(rootValue.toString());
        }

        Word newWord(word, definition, rootList);
        addWord(newWord);
    }
    return true;
}

void SandboxHandler::addRoot(QString root, QString definition)
{
    roots.insert(root, definition);
}

void SandboxHandler::addWord(Word word)
{
    words.insert(word.getName(), word);
}

bool SandboxHandler::getDefinition(const QString& item, QString& definition)
{
    if (roots.contains(item))
    {
        definition = roots[item];
        return true;
    }
    else if (words.contains(item))
    {
        definition = words[item].getDefinition();
        return true;
    }
    else
    {
        return false;
    }
}

bool SandboxHandler::createsWord(const QString& root1, const QString& root2, Word& word)
{
    // Loop through list of words, if both are contained, then return true and the word
    for (const Word& item : words) {
        QStringList roots = item.getRoots();
        if (roots.contains(root1.toLower()) && roots.contains(root2.toLower()))
        {
            word = item;
            return true;
        }
    }
    return false;
}

QString SandboxHandler::getRandomRoot()
{
    QStringList rootList = roots.keys();

    if (!rootList.isEmpty()) {

        // Generate a random index
        int randomIndex = QRandomGenerator::global()->bounded(rootList.size());

        // Get the random key
        QString randomRoot = rootList[randomIndex];
        return randomRoot;
    }

    return "";
}
