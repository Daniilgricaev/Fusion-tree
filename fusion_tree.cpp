#include<iostream>
#include<vector>
#include<cstdint>
#include<utility>

struct FusionNode{
    std::vector<int> keys;
    std::vector<uint64_t> sketches;
    std::vector<FusionNode*> children;
    bool is_leaf;

    uint64_t node_sketch;
    uint64_t sketch_mask;
    uint64_t magic_number;
    
};
class FusionTree{
    FusionNode node;
    private:
        std::vector<int> find_significant_bits(const std::vector<int>& keys){

        }
        uint64_t compare_magic_number(const std::vector<int>& sig_bits){

        }
    public:
        uint64_t compute_sketch(int key){
            uint64_t masked = key & node.sketch_mask;

            uint64_t multiplied = masked * node.magic_number;

            return multiplied & final_mask;
        }
};
std::pair<int, int>find_sketch_candidates(uint64_t query_sketch,const std::vector<uint64_t>& node_sketches){
    uint64_t packed_sketches = pack_sketches(node_sketches);

    uint64_t diff = packed_sketches - replicate_sketch(query_sketch);
    uint64_t indicator = (diff & high_bit_mask) >> sketch_width;
    int pos de_bruijn_position(indicator);

    return {pos - 1, pos};
}

FusionNode* find_predecessor(int key, FusionNode* node){
    if(!node) return nullptr;

    uint64_t query_sketch = compute_sketch(key);
    auto[candidate1,candidate2] = find_sketch_candidates(query_sketch, node->sketches);

    int pred_key = -1;
    if(candidate1 >= 0 && node->keys[candidate1]<=key){
        pred_key = node->keys[candidate1];
    }
    if(candidate2 < node->keys.size()&&
       node->keys[candidate2]<=key&&
       node->keys[candidate2]>pred_key){
        pred_key = node->keys[candidate2];
       }
}
int de_bruijn_position(uint64_t x){

}
uint64_t pack_sketches(const std::vector<uint64_t>& sketces){
    uint64_t result = 0;
    for(int i = 0; i< sketces.size(); i++){
        result = (sketces[i]<<(i * (SKETCH_WIDTH + 1)));
    }
    return result;
}