#include<stdio.h>
#include<stdlib.h>
#include <omp.h>
#include <time.h>
#include<math.h>
#include"bst.h"
#include"custom_hash.h"

hash_t tree_hash_seq(node_t *root){
    hash_t left = hash_empty(), right = hash_empty();
    if(root->left != NULL)
        left = tree_hash_seq(root->left);
    if(root->right != NULL)
        right = tree_hash_seq(root->right);
    
    return hash_combine(left, root->key, right);
}

hash_t tree_hash_parallel(node_t *root, int depth){
    
    if(depth >= 16)
        return tree_hash_seq(root);

    hash_t left = hash_empty(), right = hash_empty();

    #pragma omp task shared(left)
    if(root->left != NULL) left = tree_hash_parallel(root->left, depth + 1);

    #pragma omp task shared(right)
    if(root->right != NULL) right = tree_hash_parallel(root->right, depth + 1);

    #pragma omp taskwait
    return hash_combine(left, root->key, right);
}

int main(int argc, char **argv){
    if(argc < 3) return 1;
    long seed = strtol(argv[1], NULL, 10);
    long num_nodes = strtol(argv[2], NULL, 10);
    
    node_t *root = generate_tree(seed, num_nodes);

    
    double t0_seq = omp_get_wtime();
    hash_t hash_seq = tree_hash_seq(root);
    double t1_seq = omp_get_wtime();

    double t0_par = omp_get_wtime();
    hash_t hash_par;
    #pragma omp parallel
    {
        #pragma omp single
        {
            hash_par = tree_hash_parallel(root, 0);
        }
    }
    double t1_par = omp_get_wtime();

    printf("0x%016lx\n", hash_par);
    printf("%.6f\n", t1_seq - t0_seq);
    printf("%.6f\n", t1_par - t0_par);

    return 0;
}