using System;
using System.Runtime.InteropServices;
using System.Numerics;

public static class Lattice
{
    [UnmanagedCallersOnly(EntryPoint = "Add")]
    public static long CalculateLatticePathsDP(int gridSize)
    {
        long[,] dp = new long[gridSize + 1, gridSize + 1];
        
        for (int i = 0; i <= gridSize; i++)
        {
            dp[i, 0] = 1;
            dp[0, i] = 1;
        }

        for (int i = 1; i <= gridSize; i++)
        {
            for (int j = 1; j <= gridSize; j++)
            {
                dp[i, j] = dp[i - 1, j] + dp[i, j - 1];
            }
        }
        
        return dp[gridSize, gridSize];
    }
}
