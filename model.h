/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the University of Utah.
 * Last updated -> 04/25/2025
 *
 * model.h contains the main educational app controller logic header file.
 * The Model class serves as the central controller for the root-learning application,
 * managing root words, their definitions, and the learning progression through difficulty levels.
 */

#ifndef MODEL_H
#define MODEL_H

#include <QObject>
#include <QSettings>
#include <QDateTime>
#include "rootManager.h"
#include "sandboxHandler.h"
#include <QRandomGenerator>

class Model : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief Model constructor
     * @param parent The parent QObject
     */
    explicit Model(QObject* parent = nullptr);

    /**
     * @brief Gets the current root word being studied
     * @return String representation of the current root
     */
    QString getCurrentRoot() const;

    /**
     * @brief Gets the complete Root object for the current root
     * @return The current Root object
     */
    const Root& getWholeCurrentRoot() const;

    /**
     * @brief Gets the definition of the current root
     * @return Definition string
     */
    QString getCurrentDefinition() const;

    /**
     * @brief Gets the description of the current root
     * @return Description string
     */
    QString getCurrentDescription() const;

    /**
     * @brief Gets all words associated with the current root
     * @return Vector of words derived from the current root
     */
    QVector<QString> getCurrentWords() const;

    /**
     * @brief Gets the current challenge word for learning exercises
     * @return Challenge word string
     */
    QString getCurrentChallengeWord() const;

    /**
     * @brief Checks if a word collision is valid and triggers appropriate response
     * @param word The word to check for collision
     */
    void checkCollisionWithWord(const QString& word);

    /**
     * @brief Advances to the next root or difficulty level
     */
    void advance();

    /**
     * @brief Gets all available roots for the current level
     * @return Vector of root strings
     */
    QVector<QString> getListOfRoots() const;

    /**
     * @brief Updates the current root index
     * @param index The new index to set
     */
    void updateCurrentIndex(int index);

    /**
     * @brief Gets the current root index
     * @return Current index value
     */
    int getCurrentIndex();

    /**
     * @brief Gets the definition of the current challenge word
     * @return Challenge word definition
     */
    QString getChallengeDef() const;

    /**
     * @brief Gets the component parts of the challenge word
     * @return Vector of word parts
     */
    QVector<QString> getRootChallengeWordParts() const;

        /**
     * @brief gets qlist of built words
     * @return  returns the list of words that user has learned
     */
    QStringList getBuiltWords() const;

    /**
     * @brief appends words learned ot builtwords list
     * @param word to be appenended to list
     */
    void recordBuiltWord(const QString& word);

    /**
     * @brief isSandboxWord will check the sandbox to see if the two words are combinable
     * @param root1
     * @param root2
     * @param word - send in as an empty string. If valid word, then word be changed to the name of the combined roots
     * @return true if the word is combinable, false otherwise
     */
    bool isSandboxWord(const QString& root1, const QString& root2, Word& word);

    /*
     * @brief getTotalWordsBuilt returns the total number of words built
     * @return int of total words built
     */
    int getTotalWordsBuilt();

    /*
     * gets the date the user created their first word 
    */
    QDateTime getFirstWordDate();

    /*
     * has the user created their first word?
    */
    bool hasFirstWord();

    /*
     * resets profile data
    */
   void resetProgress();

public slots:
    /**
     * @brief spawnWord generates a new word when called
     */
    void spawnWord();

    /**
     * @brief retrieveInfo when called, retrieves the info of the given string as a root
     * @param text of the word/root
     */
    void retrieveInfo(QString itemText);

    /*
     * resets all profile data
     */
    void resetProgressClicked();

signals:
    /**
     * @brief Emits a signal with the new word/root created
     * @param text of word/root
     */
    void wordGenerated(QString text);

    /**
     * @brief definitionRetrieved emits when the definition of a root is requested
     * @param description of the root
     */
    void definitionRetrieved(QString description);

    /**
     * @brief Signal emitted when a correct word match occurs
     */
    void correctMatch();

    /**
     * @brief Signal emitted when an incorrect word match occurs
     */
    void incorrectMatch();

    /**
     * @brief Signal emitted when advancing to a new difficulty level
     * @param newLevel The new difficulty level
     */
    void levelAdvanced(RootManager::Difficulty newLevel);

    /**
     * @brief Signal emitted when all learning levels are completed
     */
    void learningComplete();

    /**
     * @brief Signal emitted when the root is changed (no parameters)
     */
    void rootChanged();

    /**
     * @brief Signal emitted to update the current root display
     */
    void updateCurrentRoot();

    /**
     * @brief Signal emitted when root is changed with index information
     * @param index The new root index
     */
    void rootChanged(int index);

    /**
     * @brief Signal emitted when the total number of words built changes
     * @param newCount The new total count of words built
     */
    void totalWordsBuiltChanged(int newCount);

    /**
     * @brief Signal emitted when the first word is ever built
     * @param date The date when the first word was built
     */
    void firstWordBuilt(QDateTime date);

private:

    /**
     *  Manages the collection of roots and tracks current root/level
     */
    RootManager rootManager;

    /**
     *  Handles the sandbox environment for word interaction
     */
    SandboxHandler sandbox;
    QVector<Root> testRoots;

    QStringList builtWords;

    /**
     * tracks total number of words the user has built
     */
    int totalWordsBuilt;

    /**
    * @brief firstWordDate is the date of the first word built
    */
    QDateTime firstWordDate;

    /**
     * @brief Whether the user has built at least one word
     */
    bool hasBuiltFirstWord;


};

#endif // MODEL_H
