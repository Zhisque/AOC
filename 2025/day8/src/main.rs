use std::path::Path;
use std::fs::File;
use std::io::{self, BufRead};

fn sq_dist_euclid(jbox_a: &Vec<i32>, jbox_b: &Vec<i32>) -> u64 {
    ((jbox_a[1] as i64 - jbox_b[1] as i64).pow(2) +
     (jbox_a[2] as i64 - jbox_b[2] as i64).pow(2) +
     (jbox_a[3] as i64 - jbox_b[3] as i64).pow(2)) as u64
}

fn find_groups(jboxes: &Vec<Vec<i32>>) -> Vec<i32> {
    let mut groups: Vec<i32> = Vec::new();
    groups.resize(jboxes.len(), 0);
    for jbox in jboxes {
        groups[(*jbox)[0] as usize] += 1;
    }
    groups
}

fn main() {
    const N_ITER_BEFORE: usize = 1000;
    let path = Path::new("src/day8.data");
    let file = File::open(path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut jboxes: Vec<Vec<i32>> = Vec::new();
    for (i, line) in reader.lines().enumerate() {
        let line: String = line.expect("Error while reading line");
        
        let mut jbox: Vec<i32> = Vec::new();
        jbox.push(i as i32);
        for val in line.split(",").collect::<Vec<&str>>() {
            jbox.push(val.parse::<i32>().expect("Couldn't parse value"));
        }
        jboxes.push(jbox);
    }

    let mut pairs: Vec<(usize, usize)> = Vec::new();
    for i in 0..jboxes.len() {
        for j in (i+1)..jboxes.len() {
            pairs.push((i,j));
        }
    }

    pairs.sort_by_cached_key(|(x, y)| sq_dist_euclid(&jboxes[*x], &jboxes[*y]));
    println!("Sorting complete");

    for pair in pairs[..N_ITER_BEFORE].iter() {
        let val_to_change = jboxes[pair.1][0];
        for j in 0..jboxes.len() {
            if jboxes[j][0] == val_to_change { jboxes[j][0] = jboxes[pair.0][0]; }
        }
    }

    let mut groups: Vec<i32> = find_groups(&jboxes)
        .iter()
        .filter(|&x| *x > 0)
        .copied().collect();
    groups.sort();
    groups.reverse();
    println!("Number of circuits: {:?}", groups.len());
    println!("Product of maxes: {}", groups[0] * groups[1] * groups[2]);

    for pair in pairs[N_ITER_BEFORE..].iter() {
        let val_to_change = jboxes[pair.1][0];
        for j in 0..jboxes.len() {
            if jboxes[j][0] == val_to_change { jboxes[j][0] = jboxes[pair.0][0]; }
        }
        if jboxes.iter().map(|jb| jb[0]).all(|œ| œ == jboxes[0][0]) {
            println!("Last connection: {:?}", pair);
            println!("Product of Xs: {}", jboxes[pair.0][1] as u64 * jboxes[pair.1][1] as u64);
            break;
        }
    }
}