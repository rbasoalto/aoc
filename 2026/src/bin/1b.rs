use std::collections::{BTreeMap, HashMap};
use std::io;

fn main() {
    let lines = io::stdin().lines();
    let mut counts: HashMap<i32, usize> = HashMap::new();
    for line in lines {
        let n: i32 = line.unwrap().parse().unwrap();
        let entry = counts.entry(n).or_insert(0);
        *entry += 1;
    }

    let mut rank: BTreeMap<usize, Vec<i32>> = BTreeMap::new();
    for c in counts {
        let entry = rank.entry(c.1).or_insert(vec![]);
        entry.push(c.0);
    }

    let mut pops: Vec<i32> = vec![];

    while let Some((_count, ids)) = rank.pop_first() {
        for id in ids {
            pops.insert(0, id);
        }
        if pops.len() >= 3 {
            break;
        }
    }

    let mut m: i128 = 1;
    for _ in 0..3 {
        let id = pops.pop().unwrap();
        m *= id as i128;
    }
    println!("{}", m);
}
