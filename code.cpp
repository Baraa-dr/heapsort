#include <iostream>
#include <cstdlib> // for rand(), srand()
#include <ctime> // for time()
#include <chrono> // for high-precision timing
#include <fstream>   // for file output


using namespace std;

        //  Merge Sort  

        void merge(int leftarray[], int rightarray[], int array[], int leftsize, int rightsize) {
    int i = 0, l = 0, r = 0; // indices

    // merge while both arrays have elements
    while (l < leftsize && r < rightsize) {
        if (leftarray[l] < rightarray[r]) {
            array[i] = leftarray[l];
            i++;
            l++;
        } else {
            array[i] = rightarray[r];
            i++;
            r++;
        }
    }

    // copy leftovers from leftarray
    while (l < leftsize) {
        array[i] = leftarray[l];
        i++;
        l++;
    }

    // copy leftovers from rightarray
    while (r < rightsize) {
        array[i] = rightarray[r];
        i++;
        r++;
    }

}


void mergeSort(int array[], int length) {
    if (length <= 1) return;

    int middle = length / 2;

    int* leftarray = new int[middle];
    int* rightarray = new int[length - middle];

    // split array into left and right
    for (int i = 0; i < middle; i++) {
        leftarray[i] = array[i];
    }
    for (int i = middle; i < length; i++) {
        rightarray[i - middle] = array[i];
    }

    // recursive sort
    mergeSort(leftarray, middle);
    mergeSort(rightarray, length - middle);

    // merge results
    merge(leftarray, rightarray, array, middle, length - middle);

    delete[] leftarray;
    delete[] rightarray;
}

    


// heap sort

void hepify(int arr[], int n, int i){
    // calculate index of left and right child
    int l = 2*i+1;
    int r = 2*i+2;
    int max =i;

    // if there is left childe and it is greater than the current largest update it to the largest index to left child
    if(l < n && arr[l] > arr[max]){
    max =l; // 1
    } 
    
    // if there is right childe and it is greater than the current largest update it to the largest index to right child
    if(r < n && arr[r] > arr[max]){
    max =r;
    }
    

    // if the lergest is not the parent node then swap it to the largest node
    if (max != i){
        swap(arr[i], arr[max]);
        hepify(arr, n, max);
        
    }
}

// function for the max heap section 
void buildHeap(int arr[], int n){
    //sart from the last node that don't have a leaf 
     for (int i = n / 2 - 1; i >= 0; i--) { 
        hepify(arr, n, i); // call the hepify function 
    }
}


// function to put them toghether and do the work 
void heapSort(int arr[], int n){
    buildHeap(arr , n);
    // every time take out the maximum element from the heap
    for(int i = n-1; i >= 0 ; i--){
        swap(arr[0] , arr[i]);
        hepify(arr , i , 0); 
    }
}




// random function

void randomN(int array[], int n){ // random
for(int i =0; i < n ; i++){
array[i]= rand ()% 100;
}
}


int main() {

srand(time(0));


 ofstream arrayFile("arrays.csv"); // store original arrays
    ofstream outFile("sorting_results.csv"); // store sorting times

    outFile << "Size,Case,Algorithm,Time(ms)" << endl;
    arrayFile << "Size,Case,Array" << endl;

// declaring the the timing section
auto start = chrono::high_resolution_clock::now();  // start timing
auto end = chrono::high_resolution_clock::now();   // end of timing 
chrono::milliseconds duration = chrono::duration_cast<chrono::milliseconds>(end - start); // to calculate the time 

    int sizes[] = {100, 1000 , 10000, 20000, 30000, 40000, 50000, 60000, 70000, 80000, 90000, 100000, 110000, 120000, 130000, 150000, 175000, 200000, 225000, 250000, 275000, 300000, 325000, 350000, 375000, 400000, 425000, 450000, 475000, 500000, 525000, 550000, 575000, 600000, 700000, 800000, 900000, 1000000,2000000, 3000000, 4000000, 5000000, 6000000 }; // multiple sizes for experiments
    int numSizes = 43;


    for(int s = 0; s < numSizes; s++){ // loop over sizes
        int size = sizes[s];
        int* array = new int[size];
        randomN(array, size); // generate random array for this size



       // write original random array
        arrayFile << size << ",Random,\"";
        for(int i=0;i<size;i++){
            arrayFile << array[i];
            if(i<size-1) arrayFile << ",";
        }
        arrayFile << "\"" << endl;

              // random side section 

cout << endl;


// merge sort

start = chrono::high_resolution_clock::now();
int* arrayCopy1 = new int[size];
for (int i = 0; i < size; i++) arrayCopy1[i] = array[i];
mergeSort(arrayCopy1, size);
delete[] arrayCopy1; // free memory
end = chrono::high_resolution_clock::now();
duration = chrono::duration_cast<chrono::milliseconds>(end - start);
outFile << size << ",Random,merge Sort," << duration.count() << "ms" << endl; // ADDED

// heap sort 
start = chrono::high_resolution_clock::now();
int* arrayCopy2 = new int[size];
for (int i = 0; i < size; i++) arrayCopy2[i] = array[i];
heapSort(arrayCopy2, size);
delete[] arrayCopy2; // free memory
end = chrono::high_resolution_clock::now();
duration = chrono::duration_cast<chrono::milliseconds>(end - start);
outFile << size << ",Random,heap Sort," << duration.count() << "ms" << endl; // ADDED


delete[] array; // deallocate array
    }

                 // sorted section 

    for(int s = 0; s < numSizes; s++){ // loop over sizes
        int size = sizes[s];
        int* array = new int[size];
  // create a sorted array
    for(int i = 0; i < size; i++) array[i] = i; // ascending order


// write sorted array in file
        arrayFile << size << ",sorted,\"";
        for(int i=0;i<size;i++){
            arrayFile << array[i];
            if(i<size-1) arrayFile << ",";
        }
        arrayFile << "\"" << endl;

cout << endl;


// merge sort

start = chrono::high_resolution_clock::now();
int* arrayCopy1 = new int[size];
for (int i = 0; i < size; i++) arrayCopy1[i] = array[i];
mergeSort(arrayCopy1, size);
delete[] arrayCopy1; // free memory
end = chrono::high_resolution_clock::now();
duration = chrono::duration_cast<chrono::milliseconds>(end - start);
outFile << size << ",sorted,merge Sort," << duration.count() << "ms" << endl; // ADDED

// heap sort 
start = chrono::high_resolution_clock::now();
int* arrayCopy2 = new int[size];
for (int i = 0; i < size; i++) arrayCopy2[i] = array[i];
heapSort(arrayCopy2, size);
delete[] arrayCopy2; // free memory
end = chrono::high_resolution_clock::now();
duration = chrono::duration_cast<chrono::milliseconds>(end - start);
outFile << size << ",sorted ,heap Sort," << duration.count() << "ms" << endl; // ADDED



    delete[] array; // deallocate array
     
    }

    // reverse sorted array


    for(int s = 0; s < numSizes; s++){ // loop over sizes
        int size = sizes[s];
        int* array = new int[size];

  // create a reverse sorted array
  for(int i = 0; i < size; i++) array[i] = size - 1 - i;

 // write original random array
        arrayFile << size << ",Reverse,\"";
        for(int i=0;i<size;i++){
            arrayFile << array[i];
            if(i<size-1) arrayFile << ",";
        }
        arrayFile << "\"" << endl;



cout << endl;


// merge sort

start = chrono::high_resolution_clock::now();
int* arrayCopy1 = new int[size];
for (int i = 0; i < size; i++) arrayCopy1[i] = array[i];
mergeSort(arrayCopy1, size);
delete[] arrayCopy1; // free memory
end = chrono::high_resolution_clock::now();
duration = chrono::duration_cast<chrono::milliseconds>(end - start);
outFile << size << ",Reverse,merge Sort," << duration.count() << "ms" << endl; // ADDED
cout << endl;



// heap sort 
start = chrono::high_resolution_clock::now();
int* arrayCopy2 = new int[size];
for (int i = 0; i < size; i++) arrayCopy2[i] = array[i];
heapSort(arrayCopy2, size);
delete[] arrayCopy2; // free memory
end = chrono::high_resolution_clock::now();
duration = chrono::duration_cast<chrono::milliseconds>(end - start);
outFile << size << ",reverse ,heap Sort," << duration.count() << "ms" << endl; // ADDED


    delete[] array; // free original array
     
    }

   arrayFile.close();
   outFile.close();
   cout << "Results saved to sorting_results.csv and arrays.csv" << endl;


}
