using System;
using System.Collections.Generic;

public class Program
{
    public static int k;
    public static List<int>[] row = new List<int>[401];
    public static List<int>[] col = new List<int>[401];
    public static bool[] check = new bool[401];
    public static bool[] finish = new bool[401];
    public static int[,] ans = new int[400, 400];
    public static bool is_correct = true;

    public static void dfs(int u, List<int>[] g, int[] f, ref int time)
    {
        check[u] = true;
        foreach (int v in g[u])
        {
            if (!check[v])
                dfs(v, g, f, ref time);
            else if (!finish[v])
            {
                is_correct = false;
                return;
            }
        }
        finish[u] = true;
        f[u] = time;
        time--;
    }

    public static void Main(string[] args)
    {
        int n, m;
        string[] inputs = Console.ReadLine().Split();
        k = int.Parse(inputs[0]);
        n = int.Parse(inputs[1]);
        m = int.Parse(inputs[2]);

        for (int i = 0; i < n; i++)
        {
            inputs = Console.ReadLine().Split();
            int u = int.Parse(inputs[0]);
            int v = int.Parse(inputs[1]);
            row[u].Add(v);
        }

        for (int i = 0; i < m; i++)
        {
            inputs = Console.ReadLine().Split();
            int u = int.Parse(inputs[0]);
            int v = int.Parse(inputs[1]);
            col[u].Add(v);
        }

        int[] f1 = new int[401];
        int time = k - 1;
        for (int i = 1; i <= k; i++)
            if (!check[i])
                dfs(i, row, f1, ref time);

        if (!is_correct)
        {
            Console.WriteLine(-1);
            return;
        }

        Array.Clear(check, 0, check.Length);
        time = k - 1;
        int[] f2 = new int[401];
        for (int i = 1; i <= k; i++)
            if (!check[i])
                dfs(i, col, f2, ref time);

        if (!is_correct)
        {
            Console.WriteLine(-1);
            return;
        }

        for (int i = 0; i < k; i++)
            ans[f1[i + 1], f2[i + 1]] = i + 1;

        for (int i = 0; i < k; i++)
        {
            for (int j = 0; j < k; j++)
                Console.Write(ans[i, j] + " ");
            Console.WriteLine();
        }
    }
}



