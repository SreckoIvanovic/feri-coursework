// CacheSim/main.cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <iomanip>
#include <random>

using namespace std;

struct MemoryCell {
    unsigned char value;
};

struct Block {
    int address = -1;                 // Base memory address
    vector<unsigned char> data;       // Block data
    int meta = 0;                     // LRU/FIFO counter
    bool dirty = false;              // Dirty bit
};

int lcg_seed = 42;
int linearCongruentialMethod() {
    int m = 256, a = 3, c = 3;
    lcg_seed = ((lcg_seed * a) + c) % m;
    return lcg_seed;
}

class CacheSim {
    int blockSize, numBlocks, addressBits;
    int cacheTime, memTime;
    string readStrategy, writeHit, writeMiss;
    string traceFile;
    vector<Block> cache;
    vector<MemoryCell> memory;
    int steps = 0, hits = 0, time = 0, memSize;
    int fifoCounter = 0;

public:
    CacheSim(int bs, int nb, int ab, int ct, int mt,
             const string& rs, const string& wh, const string& wm, const string& tf)
        : blockSize(bs), numBlocks(nb), addressBits(ab),
          cacheTime(ct), memTime(mt),
          readStrategy(rs), writeHit(wh), writeMiss(wm), traceFile(tf)
    {
        memSize = 1 << addressBits;
        memory.resize(memSize);
        for (int i = 0; i < memSize; ++i)
            memory[i].value = linearCongruentialMethod();
        cache.resize(numBlocks);
        for (auto& blk : cache)
            blk.data.resize(blockSize, 0);
    }

    void run() {
        ifstream fin(traceFile);
        string line;
        while (getline(fin, line)) {
            steps++;
            if (line.empty()) continue;
            ofstream fout("output/step" + to_string(steps) + ".txt");
            if (line[0] == 'B') {
                handleRead(line, fout);
            } else if (line[0] == 'P') {
                handleWrite(line, fout);
            }
            writeState(fout);
            fout.close();
        }
        cout << steps << "\n" << hits << "\n" << time << endl;
    }

    void handleRead(const string& cmd, ofstream& fout) {
        int addr = stoi(cmd.substr(2, 2), nullptr, 16);
        int base = addr - (addr % blockSize);
        int idx = findBlock(base);
        if (idx != -1) {
            hits++;
            time += cacheTime;
            updateStrategy(idx);
        } else {
            time += cacheTime + memTime;
            loadBlock(base);
        }
    }

    void handleWrite(const string& cmd, ofstream& fout) {
        int comma = cmd.find(',');
        int addr = stoi(cmd.substr(2, comma - 2), nullptr, 16);
        int value = stoi(cmd.substr(comma + 1, 2), nullptr, 16);
        int base = addr - (addr % blockSize);
        int offset = addr % blockSize;
        int idx = findBlock(base);

        if (idx != -1) {
            hits++;
            time += cacheTime;
            if (writeHit == "WT") {
                cache[idx].data[offset] = value;
                memory[addr].value = value;
            } else if (writeHit == "WB") {
                cache[idx].data[offset] = value;
                cache[idx].dirty = true;
            }
            updateStrategy(idx);
        } else {
            if (writeMiss == "WR") {
                time += cacheTime + memTime;
                memory[addr].value = value;
            } else if (writeMiss == "WA") {
                time += cacheTime + memTime;
                int evict = replaceBlock(base);
                for (int i = 0; i < blockSize; ++i)
                    cache[evict].data[i] = memory[base + i].value;
                cache[evict].data[offset] = value;
                cache[evict].dirty = (writeHit == "WB");
                cache[evict].address = base;
                cache[evict].meta = fifoCounter++;
            }
        }
    }

    int findBlock(int baseAddr) {
        for (int i = 0; i < numBlocks; ++i) {
            if (cache[i].address == baseAddr) return i;
        }
        return -1;
    }

    void updateStrategy(int idx) {
        if (readStrategy == "LRU") {
            cache[idx].meta = steps;
        }
    }

    void loadBlock(int base) {
        int evict = replaceBlock(base);
        for (int i = 0; i < blockSize; ++i)
            cache[evict].data[i] = memory[base + i].value;
        cache[evict].dirty = false;
        cache[evict].address = base;
        cache[evict].meta = fifoCounter++;
    }

    int replaceBlock(int base) {
        int idx = -1;
        if (readStrategy == "LRU") {
            int minStep = steps + 1;
            for (int i = 0; i < numBlocks; ++i) {
                if (cache[i].address == -1) return i;
                if (cache[i].meta < minStep) {
                    minStep = cache[i].meta;
                    idx = i;
                }
            }
        } else if (readStrategy == "FIFO") {
            int min = fifoCounter;
            for (int i = 0; i < numBlocks; ++i) {
                if (cache[i].address == -1) return i;
                if (cache[i].meta < min) {
                    min = cache[i].meta;
                    idx = i;
                }
            }
        } else if (readStrategy == "Random") {
            idx = linearCongruentialMethod() % numBlocks;
        }

        if (cache[idx].dirty && writeHit == "WB") {
            for (int i = 0; i < blockSize; ++i)
                memory[cache[idx].address + i].value = cache[idx].data[i];
        }
        return idx;
    }

    void writeState(ofstream& out) {
        for (const auto& blk : cache) {
            out << hex << setw(2) << setfill('0') << (blk.address == -1 ? 0 : blk.address) << " ";
            out << blk.dirty << " " << blk.meta << " ";
            for (auto b : blk.data)
                out << hex << setw(2) << setfill('0') << int(b) << " ";
            out << "\n";
        }
        for (int i = 0; i < memSize; i += blockSize) {
            out << hex << setw(2) << setfill('0') << i << " ";
            for (int j = 0; j < blockSize && i + j < memSize; ++j)
                out << hex << setw(2) << setfill('0') << int(memory[i + j].value) << " ";
            out << "\n";
        }
    }
};

int main(int argc, char* argv[]) {
    if (argc != 10) {
        cerr << "Uporaba: ./CacheSim [blockSize] [numBlocks] [addressBits] [cacheTime] [memTime] [readStrategy] [writeHit] [writeMiss] [file]\n";
        return 1;
    }

    CacheSim sim(
        stoi(argv[1]), stoi(argv[2]), stoi(argv[3]),
        stoi(argv[4]), stoi(argv[5]),
        argv[6], argv[7], argv[8], argv[9]);

    sim.run();
    return 0;
}
