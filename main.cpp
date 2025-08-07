/**
 * This work was produced as a team by Mary Clancy, Eric Nguyen, Jacob Nguyen, Mark McLeod, Jake Ryan and Sadie Bowen
 * for the purposes of CS3505 Spring 2025, Final Project.
 * Our github repository -> https://github.com/UofU-CS3505/cs3505-assignment9-maryclancyyyy.git
 * Our education app is designed to teach the user the semantics of latin root
 * words and how they percolate into the english language.
 **/

#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
