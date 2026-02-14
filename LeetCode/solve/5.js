class Manacher {
    constructor(s) {
        this.ms = "@";
        for (let c of s) this.ms += "#" + c;
        
        this.ms += "#$";
        this.d = new Array(this.ms.length).fill(0);
        this.runManacher()
    }
    
    runManacher() {
        let n = this.ms.length;
        let l = 0, r = 0;

        for (let i = 1; i < n - 1; i++) {
            let mirror = l + r - 1;
            if (mirror >= 0 && mirror < n) {
                this.d[i] = Math.max(0, Math.min(r - i, this.d[mirror]));
            } else {
                this.d[i] = 0;
            }

            while (i + 1 + this.d[i] < n
                && i - 1 - this.d[i] >= 0
                && this.ms[i + 1 + this.d[i]] === this.ms[i - 1 - this.d[i]]) {
                    ++this.d[i];
                }
            
                if (i + this.d[i] > r) {
                    l = i - this.d[i];
                    r = i + this.d[i];
                }
        }
    }

    getLongest(cen, odd) {
        let pos = 2 * cen + 2 + (odd === 0 ? 1 : 0);
        return this.d[pos];
    }

    check(l, r) {
        let len = r - l + 1;
        return len <= this.getLongest((l + r) >> 1, len % 2);
    }
}

function getLongestPal(s) {
    let n = s.length, maxLen = 1, start = 0;
    const M = new Manacher(s);

    for (let i = 0; i < n; i++) {
        let oddLen = M.getLongest(i, 1);
        if (oddLen > maxLen) {
            start = i - Math.floor((oddLen - 1) / 2);
        }
        let evenLen = M.getLongest(i, 0);
        if (evenLen > maxLen) {
            start = i - Math.floor((evenLen - 1) / 2);
        }

        maxLen = Math.max(maxLen, Math.max(oddLen, evenLen));
    }

    return s.substring(start, start + maxLen);
}

/**
 * @param {string} s
 * @return {string} Palindromic Substring
 */
let longestPalindrome = function(s) {
    return getLongestPal(s);
}