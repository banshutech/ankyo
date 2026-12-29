use std::collections::HashMap;
use std::{fs, io};

type Counts = HashMap<String, usize>;

struct Counter {
    words: Counts,
}

impl Counter {
    fn add_line(&mut self, line: &str) {
        for word in line.split_whitespace() {
            *self.words.entry(word.to_lowercase()).or_insert(0) += 1;
        }
    }
}

fn main() -> io::Result<()> {
    let text = fs::read_to_string("input.txt")?;
    let mut counter = Counter {
        words: Counts::new(),
    };
    for line in text.lines() {
        counter.add_line(line);
    }

    let mut ranking: Vec<_> = counter.words.iter().collect();
    ranking.sort_by(|(_, a), (_, b)| b.cmp(a));
    if !ranking.is_empty() {
        // SAFETY: 空でないことは確認済み
        let (word, count) = unsafe { ranking.get_unchecked(0) };
        println!("{word} は {count} 回");
    }
    Ok(())
}
