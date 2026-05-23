#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;

class song {
public:
    vector<int> id;
    vector<string> name;
    vector<string> artist;
    vector<string> genre;
    vector<int> duration;
    vector<int> likedIds;   // moved here so playSong can access
    int count;

    song() {
        count = 0;
    }

    song(vector<int> id, vector<string> name, vector<string> artist, vector<string> genre, vector<int> duration, vector<int> likedIds,int count) {
        this->id = id;
        this->name = name;
        this->artist = artist;
        this->genre = genre;
        this->duration = duration;
        this->likedIds = likedIds;
        this->count = 0;
    }

    void display() {
    int n;
    cout << "enter the number of songs: ";
    cin >> n;

    name.resize(n);
    id.resize(n);
    artist.resize(n);
    genre.resize(n);
    duration.resize(n);

    for (int i = 0; i < name.size(); i++) {
        cout << "enter the " << i+1 << " song name: ";
        cin >> name[i];

        cout << "enter the id of song " << i+1 << ": ";
        cin >> id[i];

        cout << "enter the artist of song " << i+1 << ": ";
        cin >> artist[i];

        cout << "enter the genre of song " << i+1 << ": ";
        cin >> genre[i];

        cout << "enter the duration of song " << i+1 << ": ";
        cin >> duration[i];
        cout << endl;
    }

    cout << "\nSongs added successfully!\n";
}


    void like() {
        string choice;
        likedIds.clear();   // reset before use

        for (int i = 0; i < name.size(); i++) {
            cout << "Did you like the song \"" << name[i] << "\"? (yes/no): ";
            cin >> choice;

            if (choice == "yes") {
                likedIds.push_back(id[i]);   // mark this song as liked
                cout << "Song liked and added to favourite library......\n";
            } else {
                cout << "Song Disliked........\n";
            }
        }

        cout << "________LIKED SONGS____________\n";
        for (int likedId : likedIds) {
            for (int i = 0; i < id.size(); i++) {
                if (id[i] == likedId) {
                    cout << "ID: " << id[i]
                         << " | Name: " << name[i]
                         << " | Artist: " << artist[i]
                         << " | Genre: " << genre[i]
                         << " | Duration: " << duration[i] << endl;
                }
            }
        }
    }

    void playSong() {
        for (int i = 0; i < name.size(); i++) {
            bool liked = false;
            for (int likedId : likedIds) {
                if (id[i] == likedId) {
                    liked = true;
                    break;
                }
            }

            if (liked) {
                cout << "Song Played........\n";
                cout << "ID: " << id[i]
                     << " | Name: " << name[i]
                     << " | Artist: " << artist[i]
                     << " | Genre: " << genre[i]
                     << " | Duration: " << duration[i] << endl;
                     count ++;
            } else {
                cout << "Like the Song to Play: " << name[i] << endl;
            }
        }
    }

    void show() {
        cout << "=== ALL SONGS ===\n";
        for (int i = 0; i < name.size(); i++) {
            cout << "SONG NAME: " << name[i] << endl;
            cout << "SONG ID: " << id[i] << endl;
            cout << "SONG ARTIST: " << artist[i] << endl;
            cout << "SONG GENRE: " << genre[i] << endl;
            cout << "SONG DURATION: " << duration[i] << endl;
            cout << "TOTAL LIKED SONGS: " << count << endl;
            cout << "-----------------------------\n";
        }
    }
};
class node {
public:
    string song;
    node* next;
    node* prev;
    node(string s) {
        song = s;
        next = NULL;
        prev = NULL;
    }
};

class playlist {
private:
    node* head;
    node* tail;
    node* curr;
public:
    playlist() {
        head = NULL;
        tail = NULL;
        curr = NULL;
    }
    void end(string s) {
        node* newnode = new node(s);
        if (head == NULL) {
            head = tail = curr = newnode;   // first song
        } else {
            tail->next = newnode;
            newnode->prev = tail;          // link back to previous tail
            tail = newnode;                // update tail
        }
    }

    void playNext() {
        if (curr == NULL || curr->next == NULL) {
            cout << "There's no next song....." << endl;
        } else {
            curr = curr->next;
            cout << "Playing next song: " << curr->song << endl;
        }
    }

    void playPrev() {
        if (curr == NULL || curr->prev == NULL) {
            cout << "There's no previous song....." << endl;
        } else {
            curr = curr->prev;
            cout << "Playing previous song: " << curr->song << endl;
        }
    }

    int search(string songName) {   // ✅ corrected type
       node* temp = head;
       int idx = 0;
       while (temp != NULL) {
           if (temp->song == songName) {
               return idx;
           }
           temp = temp->next;
           idx++;
       }
       return -1;
    }
    int searchByArtist(string artist) {   // ✅ corrected type
       node* temp = head;
       int idx = 0;
       while (temp != NULL) {
           if (temp->song == artist) {
               return idx;
           }
           temp = temp->next;
           idx++;
       }
       return -1;
    }

    void showPlaylist() {
        node* temp = head;
        cout << "=== PLAYLIST ===" << endl;
        while (temp != NULL) {
            cout << temp->song << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
};
int main() {
    song s;          // default constructor
    s.display();     // interactive input
    s.like();        // like/dislike songs
    s.playSong();    // play liked songs
    s.show();        // show all songs with details

    playlist pl;
    string p1;
    cout << "enter the song to push end: ";
    cin >> p1;
    pl.end(p1);

    cout << "\n=== PLAYLIST CLASS DEMO ===\n";
    pl.showPlaylist();

    pl.playNext();
    pl.playNext();
    pl.playPrev();

    string e;
    cout << "enter the song to search: ";
    cin >> e;
    cout << "Search result: Index = " << pl.search(e) << endl;

    string a;
    cout << "enter the song artist to search: ";
    cin >> a;
    cout << "Search by artist result: Index = " << pl.searchByArtist(a) << endl;

    return 0;
}
