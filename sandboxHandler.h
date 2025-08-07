/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the Unviersity of Utah.
 * Last updated -> 04/25/2025
 *
 * The SandboxHandler class manages the storage and manipulation of root words in a sandbox environment,
 * allowing for the creation of relationships between various roots and derived words.
 */

#ifndef SANDBOXHANDLER_H
#define SANDBOXHANDLER_H

#include "root.h"
#include <QVector>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "word.h"
#include <QStringList>
#include <QRandomGenerator>

class SandboxHandler
{

public:
    /**
     * @brief SandboxHandler default constructor
     * Creates a new SandboxHandler instance
     */
    SandboxHandler();

    /**
     * @brief getRandomRoot returns a random root from the list of roots
     * @return name of root
     */
    QString getRandomRoot();

    /**
     * @brief createsWord checks the list of words to see if the two roots make a valid word
     * @param root1
     * @param root2
     * @param wordName - will change the word to returned word if existing
     * @return true if valid combo, false otherwise
     */
    bool createsWord(const QString& root1, const QString& root2, Word& word);

    /**
     * @brief getDefinition will return the definition of the word/root if it exists
     * @param item - name of word/root
     * @param definition - send in an empty string, will be changed to definition of the word if exists
     * @return true or false depending on status
     */
    bool getDefinition(const QString& item, QString& definition);

    /**
     * @brief loadItems loads all the items from the JSON into the sandbox handler
     * @param filePath - path of JSON file
     * @return
     */
    bool loadItems(const QString& filePath);

private:
    /**
     * @brief Adds an item to the sandbox
     * @param root - name of root
     * @param definition - def of root
     */
    void addRoot(QString root, QString definition);

    /**
     * @brief addWord adds a word to the sandbox
     * @param word - name of word
     * @param definition - def of word
     * @param roots - roots that make up this word
     */
    void addWord(Word word);

    QMap<QString, QString> roots;
    QMap<QString, Word> words;

};

#endif // SANDBOXHANDLER_H
