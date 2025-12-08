use std::mem::swap;
use std::path::Path;
use std::fs::File;
use std::io::{self, BufRead};

fn sq_dist_euclid(jbox_a: &Vec<i32>, jbox_b: &Vec<i32>) -> u64 {
    ((jbox_a[1] as i64 - jbox_b[1] as i64).pow(2) +
     (jbox_a[2] as i64 - jbox_b[2] as i64).pow(2) +
     (jbox_a[3] as i64 - jbox_b[3] as i64).pow(2)) as u64
}

fn search_min_link_over(jboxes: &Vec<Vec<i32>>, min_accepted: u64) -> (usize, usize) {
    let mut min = (0, 0);
    let mut val_min = u64::max_value();
    for i in 0..jboxes.len() {
        for j in i+1..jboxes.len() {
            let dist = sq_dist_euclid(&jboxes[i], &jboxes[j]);
            if dist > min_accepted && dist < val_min {
                min = (i, j);
                val_min = dist;
            }
        }
    }

    min
}

fn find_groups(jboxes: &Vec<Vec<i32>>) -> Vec<i32> {
    let mut groups: Vec<i32> = Vec::new();
    groups.resize(jboxes.len(), 0);
    for jbox in jboxes {
        groups[(*jbox)[0] as usize] += 1;
    }
    groups
}

fn find_3maxes(vals: Vec<i32>) -> (i32, i32, i32) {
    let mut maxes = (0, 0, 0);
    for val in vals {
        if val > maxes.2 {
            maxes.2 = val;
        }
        if maxes.2 > maxes.1 {
            swap(&mut maxes.2, &mut maxes.1);
        }
        if maxes.1 > maxes.0 {
            swap(&mut maxes.1, &mut maxes.0);
        }
    }
    maxes
}

fn main() {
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
        assert_eq!(jbox.len(), 4);
        jboxes.push(jbox);
    }

    let mut min_value = 0;
    for _i in 0..10 {
        let min = search_min_link_over(&jboxes, min_value);
        min_value = sq_dist_euclid(&jboxes[min.0], &jboxes[min.1]);
        let val_to_change = jboxes[min.1][0];
        for i in 0..jboxes.len() {
            if jboxes[i][0] == val_to_change { jboxes[i][0] = jboxes[min.0][0]; }
        }
        if _i % 100 == 0 {println!("{} end", _i);}
        //println!("{:?} ---> {:?} in {}", jboxes[min.0], jboxes[min.1], min_value);
    }

    let groups = find_groups(&jboxes);
    let groups: Vec<i32> = groups.iter().filter(|&x| *x > 0).copied().collect();
    println!("Number of circuits: {:?}", groups.len());
    let maxes = find_3maxes(groups);
    println!("Maxes: {:?}", maxes);
    println!("Product: {}", maxes.0 * maxes.1 * maxes.2);

    loop {
        let min = search_min_link_over(&jboxes, min_value);
        min_value = sq_dist_euclid(&jboxes[min.0], &jboxes[min.1]);
        let val_to_change = jboxes[min.1][0];
        for i in 0..jboxes.len() {
            if jboxes[i][0] == val_to_change { jboxes[i][0] = jboxes[min.0][0]; }
        }
        if jboxes.iter().map(|x| x[0]).all(|œ| œ == jboxes[0][0]) {
            println!("{:?} ---> {:?} in {}", jboxes[min.0], jboxes[min.1], min_value);
            break;
        }
    }    
}
