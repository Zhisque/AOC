use std::collections::HashMap;
use std::path::Path;
use std::fs::File;
use std::io::{self, BufRead};

fn parse_graph(reader: io::BufReader<File>) 
        -> (HashMap<String, Vec<String>>, HashMap<String, Vec<String>>) {
    let mut succ: HashMap<String, Vec<String>> = HashMap::new();
    let mut pred: HashMap<String, Vec<String>> = HashMap::new();
    for line in reader.lines() {
        let line = line.expect("Couldn't read line");
        let (machine, outputs) = line.split_once(':').expect("Couldn't split");
        let outputs = outputs.split_whitespace().map(|s| s.to_string()).collect::<Vec<String>>();
        succ.insert(machine.to_string(), outputs.clone());
        for node in outputs {
            let node = node.to_string();
            if pred.contains_key(&node) {
                pred.get_mut(&node).expect("Impossible scenario").push(machine.to_string());
            } else {
                pred.insert(node, vec![machine.to_string()]);
            }
        }
        if !pred.contains_key(machine) {
            pred.insert(machine.to_string(), vec![]);
        }
    }
    succ.insert("out".to_string(), vec![]);
    (succ, pred)
}

fn bellmann_order(succ: &HashMap<String, Vec<String>>, pred: &HashMap<String, Vec<String>>) 
        -> Vec<String> {
    let mut constructor = succ.clone();
    let mut order: Vec<String> = Vec::new();
    for _ in 0..constructor.len() {
        let childless_key = constructor.iter()
            .find(|(key, value)| 
            value.len() == 0 && !order.contains(*key))
            .map(|(key, _)| key.clone())
            .expect("Couldn't find orphan node");

        order.push(childless_key.clone());
        for parent in pred.get(&childless_key).expect("Couldn't find key") {
            constructor.get_mut(parent).expect("Couldn't find key")
                .retain(|x| x != &childless_key);
        }
    }
    order.reverse();
    order
}

fn get_paths_between(pred: &HashMap<String, Vec<String>>, machines: &Vec<String>, 
        in_mac: String, out_mac: String) -> u64 {
    let mut n_paths: HashMap<String, u64> = HashMap::new();
    for machine in machines.iter() {
        if *machine == in_mac {
            n_paths.insert(machine.clone(), 1);
        } else {
            n_paths.insert(machine.clone(), pred.get(machine).expect("Key not found")
                .iter().map(|mac| n_paths.get(mac).expect("Path not found"))
                .sum()
            );
        }
    }
    *n_paths.get(&out_mac.to_string()).expect("Out value not found")
}

fn main() {
    let path = Path::new("src/day11.data");
    let file = File::open(path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let (succ, pred) = parse_graph(reader);
    let machines: Vec<String> = bellmann_order(&succ, &pred);
    println!("Paths you -> out: {}", get_paths_between(&pred, &machines, "you".to_string(), "out".to_string()));
    
    let fft = machines.iter()
        .position(|x| *x == "fft".to_string())
        .expect("Couldn't find FFT machine");
    let dac = machines.iter()
        .position(|x| *x == "dac".to_string())
        .expect("Couldn't find DAC machine");

    if fft < dac {
        println!("Paths svr -> fft -> dac -> out : {}", 
            get_paths_between(&pred, &machines, "svr".to_string(), "fft".to_string()) *
            get_paths_between(&pred, &machines, "fft".to_string(), "dac".to_string()) *
            get_paths_between(&pred, &machines, "dac".to_string(), "out".to_string())
        );
    } else {
        println!("Paths svr -> dac -> fft -> out : {}", 
            get_paths_between(&pred, &machines, "svr".to_string(), "dac".to_string()) *
            get_paths_between(&pred, &machines, "dac".to_string(), "fft".to_string()) *
            get_paths_between(&pred, &machines, "fft".to_string(), "out".to_string())
        );
    }
}
