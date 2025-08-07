/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the University of Utah.
 * Last updated -> 04/21/2025
 *
 * root.cpp contains the implementation of the Root class methods
 */

#include "root.h"

Root::Root()
    : rootWord(""), definition(""), description(""), relatedWords({}),
    challengeWord(""), challengeDefinition(""), challengeWordParts({})
{
}

Root::Root(const QString& root,
           const QString& def,
           const QString& desc,
           const QVector<QString>& relatedWords,
           const QString& challenge,
           const QString& challengeDef,
           const QVector<QString>& wordParts)
    : rootWord(root),
    definition(def),
    description(desc),
    relatedWords(relatedWords),
    challengeWord(challenge),
    challengeDefinition(challengeDef),
    challengeWordParts(wordParts)
{
}

QString Root::getRootWord() const
{
    return rootWord;
}

QString Root::getDefinition() const
{
    return definition;
}

QString Root::getDescription() const
{
    return description;
}

QVector<QString> Root::getRelatedWords() const
{
    return relatedWords;
}

QString Root::getChallengeWord() const
{
    return challengeWord;
}

QString Root::getChallengeDefinition() const
{
    return challengeDefinition;
}

QVector<QString> Root::getChallengeWordParts() const
{
    return challengeWordParts;
}

void Root::setRootWord(const QString& root)
{
    rootWord = root;
}

void Root::setDefinition(const QString& def)
{
    definition = def;
}

void Root::setDescription(const QString& desc)
{
    description = desc;
}

void Root::setRelatedWords(const QVector<QString>& words)
{
    relatedWords = words;
}

void Root::setChallengeWord(const QString& challenge)
{
    challengeWord = challenge;
}

void Root::setChallengeDefinition(const QString& challengeDef)
{
    challengeDefinition = challengeDef;
}

void Root::setChallengeWordParts(const QVector<QString>& wordParts)
{
    challengeWordParts = wordParts;
}
