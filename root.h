/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the University of Utah.
 * Last updated -> 04/25/2025
 *
 * root.h contains the Root class that represents Latin root words and their associated information
 */

#ifndef ROOT_H
#define ROOT_H

#include <QString>
#include <QVector>
#include <QMap>

/**
 * @class Root
 * @brief Represents a Latin root word and associated information.
 *
 * The Root class encapsulates a Latin root word, its meaning, a list of related words, a challenge word, its definition,
 * and the parts that make up the challenge word. It provides getter and setter functions to interact with this data.
 */
class Root
{
public:
    /**
     * @brief Default constructor for Root.
     *
     * Initializes the root word, definition, related words, challenge word, challenge definition, and challenge word parts
     * with default empty values.
     */
    Root();

    /**
     * @brief Parameterized constructor for Root.
     *
     * Initializes the Root object with the provided root word, definition, related words, challenge word,
     * challenge word definition, and parts of the challenge word.
     *
     * @param root The Latin root word.
     * @param def The definition of the root word.
     * @param desc The information about the root word
     * @param relatedWords Words that contain this root.
     * @param challenge The challenge word associated with this root.
     * @param challengeDef The definition of the challenge word.
     * @param wordParts The component parts of the challenge word.
     */
    Root(const QString& root,
         const QString& def,
         const QString& desc,
         const QVector<QString>& relatedWords,
         const QString& challenge,
         const QString& challengeDef,
         const QVector<QString>& wordParts);

    // Getters

    /**
     * @brief Retrieves the root word.
     *
     * @return The Latin root word.
     */
    QString getRootWord() const;

    /**
     * @brief Retrieves the definition of the root word.
     *
     * @return The definition of the root word.
     */
    QString getDefinition() const;

    /**
     * @brief Retrieves the definition of the root word.
     *
     * @return The definition of the root word.
     */
    QString getDescription() const;

    /**
     * @brief Retrieves the list of words that contain this root.
     *
     * @return A vector of related words.
     */
    QVector<QString> getRelatedWords() const;

    /**
     * @brief Retrieves the challenge word associated with this root.
     *
     * @return The challenge word.
     */
    QString getChallengeWord() const;

    /**
     * @brief Retrieves the definition of the challenge word.
     *
     * @return The definition of the challenge word.
     */
    QString getChallengeDefinition() const;

    /**
     * @brief Retrieves the parts of the challenge word.
     *
     * @return A vector of the challenge word's parts.
     */
    QVector<QString> getChallengeWordParts() const;

    // Setters

    /**
     * @brief Sets the root word.
     *
     * @param root The new root word.
     */
    void setRootWord(const QString& root);

    /**
     * @brief Sets the definition of the root word.
     *
     * @param def The new definition.
     */
    void setDefinition(const QString& def);

    /**
     * @brief Sets the description of the root word.
     *
     * @param def The new description.
     */
    void setDescription(const QString& desc);

    /**
     * @brief Sets the list of related words.
     *
     * @param words A vector of related words to set.
     */
    void setRelatedWords(const QVector<QString>& words);

    /**
     * @brief Sets the challenge word associated with the root.
     *
     * @param challenge The new challenge word.
     */
    void setChallengeWord(const QString& challenge);

    /**
     * @brief Sets the definition of the challenge word.
     *
     * @param challengeDef The new challenge word definition.
     */
    void setChallengeDefinition(const QString& challengeDef);

    /**
     * @brief Sets the parts of the challenge word.
     *
     * @param wordParts A vector of the new challenge word parts.
     */
    void setChallengeWordParts(const QVector<QString>& wordParts);

    /**
     * @brief isValidCombination checks the root to see if the suffix sent is valid
     * @param suffix
     * @return true if valid, false otherwise
     */
    bool isValidCombination(const QString& suffix) const;

    /**
     * @brief addValidCombination adds a valid combo to the root
     * @param suffix combo
     * @param fullWord full word of new valid combo
     *
     */
    void addValidCombination(const QString& suffix, const QString& fullWord);

private:
    QString rootWord; /**< The Latin root word. */
    QString definition; /**< The definition of the root word. */
    QString description; /**< The description of the root word. */
    QVector<QString> relatedWords; /**< Words that contain the root word. */
    QString challengeWord; /**< The challenge word associated with the root word. */
    QString challengeDefinition; /**< The definition of the challenge word. */
    QVector<QString> challengeWordParts; /**< The parts that make up the challenge word. */

    // Map of suffixes to valid words they form with this root
    QMap<QString, QString> validCombinations;
};

#endif // ROOT_H
