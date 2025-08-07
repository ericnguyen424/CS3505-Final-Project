/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the University of Utah.
 * Last updated -> 04/23/2025
 *
 * word.cpp contains the implementation of the Word class methods
 */

#include "word.h"

Word::Word()
    : word(""),
    definition(""),
    roots(QStringList())
{}

Word::Word(QString word, QString definition, QStringList roots): word(word), definition(definition), roots(roots)
{
}

QString Word::getName() const {
    return word;
}
QString Word::getDefinition() const {
    return definition;
}
QStringList Word::getRoots() const {
    return roots;
};
