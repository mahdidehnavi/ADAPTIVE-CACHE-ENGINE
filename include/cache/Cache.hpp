#ifndef CACHE_HPP
#define CACHE_HPP

class Cache{

    int capacity;
    // ReplacmentPolicy * active;   <<<<<<< Javad Ino piade konnnnn  >>>>>>
    // AdaptiveController ;
    int Switch_count;
    // enum mode ;

    public:

    void Create(int capacity);
    void Put(char  key , int value);
    int Get (char key );
    void Remove(char key);
    void clear();
    void SetModeFIFO();
    void SetModeLRU();
    void SetModeAdaptive(); //active adaptive
    void SetActivePolicy(); // taein eshare gar siasat faEal

};

#endif /* CACHE_HPP */
